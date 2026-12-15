// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameObjectManager.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameObjectManager::vfunc_00 (0x004F0160, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameObjectManager::vfunc_00 (0x004F0160, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004EF830(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameObjectManager
{
public:
    virtual GameObjectManager* vfunc_00(int a1);
};

GameObjectManager* GameObjectManager::vfunc_00(int a1)
{
    sub_004EF830();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GameObjectManager::vfunc_01 (0x004F03E0, 109 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Lazily creates a handle on first use and, for one flag value, sends two updates.
// ============================================================================
// bin: pc
// va: 0x004F03E0
// what: Lazily creates a handle on first use and, for one flag value, sends two updates.
// tool: claude-haiku
extern "C" char DAT_0073CD40[];
extern "C" char DAT_007C7AB0[];
extern "C" char DAT_007B8C70[];
extern "C" int __cdecl sub_00444540(int a1, int a2);
extern "C" int __cdecl sub_007027CC(int a1, int a2, int a3, int a4, int a5);

class Base_004F02D0
{
public:
    void sub_004F02D0(int a1, int a2, int a3);
};

class Class_004F03E0
{
public:
    int sub_004F03E0(int a1, int a2);
    char m_pad00[0x30];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
    char m_pad38[0x3c - 0x38];
    int m_Field3C; // +0x3C
};

int Class_004F03E0::sub_004F03E0(int a1, int a2)
{
    int r;

    if (m_Field3C == 0) {
        r = sub_00444540((int)DAT_0073CD40, 0);
        m_Field3C = sub_007027CC(r, 0, (int)DAT_007B8C70, (int)DAT_007C7AB0, 0);
    }
    if (a2 == 0x80) {
        ((Base_004F02D0*)this)->sub_004F02D0(a1, m_Field34, 0);
        ((Base_004F02D0*)this)->sub_004F02D0(a1, m_Field30, 0);
        return 4;
    }
    return 1;
}

// ============================================================================
// [VERIFIED] GameObjectManager::vfunc_02 (0x004F0450, 344 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Dispatches one of two handlers to selected member lists and performs related updates according to the mode and phase.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F0450.cpp --va 0x004F0450 --bin pc --match sub_004F0450@Class_004F0450
// bin: pc
// what: Dispatches one of two handlers to selected member lists and performs related updates according to the mode and phase.
// va: 0x004F0450
// tool: claude-haiku
// how: read

struct V3 {
    int x;
    int y;
    int z;
};

extern "C" V3 * __cdecl sub_005601F0(void);
extern "C" void __cdecl sub_0059C1C0(V3);
extern "C" void __cdecl sub_0057C0F0(int);
void __cdecl sub_005E1BB0(...);

struct Scope {
    int pad;
    Scope() { sub_005E1BB0(4); }
    ~Scope() { sub_005E1BB0(); }
};

class Class_004F0450 {
  public:
    void sub_004F0450(int a1, int a2, int a3);
    void sub_004EFA10(int);
    void sub_004EFA70(int);
    void sub_004F02D0(int, int, int);
    void sub_004F0310(int, int, int);
    void sub_004F0350(int);
    char m_pad00[0xC];
    int m_Field0C;
    int m_Field10;
    int m_Field14;
    int m_Field18;
    int m_Field1C;
    int m_Field20;
    int m_Field24;
    int m_Field28;
    int m_Field2C;
    int m_Field30;
    int m_Field34;
};

void Class_004F0450::sub_004F0450(int a1, int a2, int a3) {
    Scope scope;
    if (a2 == 128) {
        sub_004F02D0(a1, m_Field34, 0);
        sub_004F02D0(a1, m_Field30, 0);
    } else if (a3 == 1) {
        sub_004F02D0(a1, m_Field20, 0);
        sub_004F02D0(a1, m_Field0C, 0);
        sub_004F02D0(a1, m_Field10, 0);
        sub_004EFA10(a1);
        V3 v = *sub_005601F0();
        sub_0059C1C0(v);
        sub_004F0350(a1);
        sub_004F02D0(a1, m_Field18, 0);
        sub_004F02D0(a1, m_Field1C, 0);
        sub_004F02D0(a1, m_Field28, 0);
        sub_0057C0F0(a1);
    } else if (a3 == 2) {
        sub_004F0310(a1, m_Field20, 0);
        sub_004F0310(a1, m_Field2C, 0);
        sub_004EFA70(a1);
        sub_004F0310(a1, m_Field1C, 0);
    }
}

// ============================================================================
// [VERIFIED] GameObjectManager::vfunc_03 (0x004F05B0, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Hands its first argument, the value at +0x34 and 0 to 0x22BE40 of the same object; returns 4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004F05B0.cpp --va 0x004F05B0 --bin pc --match 'vfunc_03@GameObjectManager@'
// bin: pc
// va: 0x004F05B0
// what: Hands its first argument, the value at +0x34 and 0 to 0x22BE40 of the same object; returns 4.
// how: twin
// unit: byte twin of xb 0x0022C0E0 (xb_0022C0E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class GameObjectManager
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1, int a2);
    void sub_004F02D0(int a1, int a2, int a3);
    char m_pad04[0x30];
    int m_Field34;               // +0x34
};

int GameObjectManager::vfunc_03(int a1, int a2)
{
    sub_004F02D0(a1, m_Field34, 0);
    return 4;
}

