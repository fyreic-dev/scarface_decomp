// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/EffectManager.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::prop::EffectManager::vfunc_09 (0x0067C000, 62 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0067C000
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0067C000.cpp --va 0x0067C000 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@EffectManager@prop@pure3d@@|vfunc_09@EffectManager@prop@pure3d@' --size 62

extern "C" int __cdecl sub_006DC350(void);
extern "C" void __cdecl sub_006DC360(int);

class Helper {
public:
    void sub_0067BAF0(int, int, int);
};

class Class_0067C000
{
public:
    void sub_0067C000(int a1, int a2, int a3);
    char m_pad00[0x10];
    volatile int m_Field10;
    char m_pad14[0x4];
    Helper* m_Field18;
};

void Class_0067C000::sub_0067C000(int a1, int a2, int a3)
{
    int value = m_Field10;
    int result = sub_006DC350();
    sub_006DC360(value);
    m_Field18->sub_0067BAF0(a1, a2, a3);
    sub_006DC360(result);
}

// ============================================================================
// [VERIFIED] pure3d::prop::EffectManager::vfunc_03 (0x0067C9D0, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Tears down the object by releasing its two held sub-objects and freeing it when the low flag bit is set.
// ============================================================================
// bin: pc
// va: 0x0067C9D0
// what: Tears down the object by releasing its two held sub-objects and freeing it when the low flag bit is set.
// how: read
// tool: claude-haiku
extern "C" char DAT_0076990C[];
extern "C" void __cdecl sub_006E9810(void*);

struct Obj
{
    virtual void v0();
    virtual void v1();
};

class Cls
{
public:
    Cls* sub_0067C9D0(int a1);
    void sub_0043D6E0();
    volatile int m_vt;
    char m_pad04[0x8];
    Obj* volatile m_0C;
    char m_pad10[0x8];
    Obj* volatile m_18;
};

Cls* Cls::sub_0067C9D0(int a1)
{
    m_vt = (int)DAT_0076990C;
    Obj* t = m_0C;
    if (t) {
        t->v1();
        m_0C = 0;
    }
    Obj* u = m_18;
    if (u) {
        u->v1();
        m_18 = 0;
    }
    sub_0043D6E0();
    if (a1 & 1) {
        sub_006E9810(this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::prop::EffectManager::vfunc_07 (0x0067CE70, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a method on each entry of a counted list in order.
// ============================================================================
// bin: pc
// va: 0x0067CE70
// what: Calls a method on each entry of a counted list in order.
// tool: claude-haiku
struct BaseY { void sub_0067C470(int); };

class Class_0067CE70 {
public:
    void sub_0067CE70();
    char m_pad00[0x18];
    BaseY* m_18;
};

void Class_0067CE70::sub_0067CE70()
{
    BaseY* edi = m_18;
    int esi = 0;
    char* p = (char*)edi;
    if (*(int*)(p + 0xc) > 0) {
        do {
            edi->sub_0067C470(esi);
            esi += 1;
        } while (esi < *(int*)((char*)edi + 0xc));
    }
}

// ============================================================================
// [VERIFIED] pure3d::prop::EffectManager::vfunc_08 (0x0067CEA0, 52 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0067CEA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0067CEA0.cpp --va 0x0067CEA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@EffectManager@prop@pure3d@@|vfunc_08@EffectManager@prop@pure3d@' --size 52

// Same machine code as pure3d::prop::EffectManager::vfunc_08 (Proto 0x002104F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::prop::EffectManager::vfunc_08 (Proto 0x0067CEA0, 52 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field18
{
    void sub_0067CC00(int);
};

extern "C" int __cdecl sub_006DC350(void);
extern "C" void __cdecl sub_006DC360(int);

namespace pure3d { namespace prop {

class EffectManager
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
    virtual void vfunc_08(int a1);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x4];
    Field18* m_Field18; // +0x18
};

void EffectManager::vfunc_08(int a1)
{
    int value, result;

    value = m_Field10;
    result = sub_006DC350();
    sub_006DC360(value);
    m_Field18->sub_0067CC00(a1);
    sub_006DC360(result);
}

} }

