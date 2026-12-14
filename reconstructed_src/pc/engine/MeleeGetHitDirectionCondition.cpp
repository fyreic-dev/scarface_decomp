// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MeleeGetHitDirectionCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MeleeGetHitDirectionCondition::vfunc_08 (0x0040F560, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F560
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F560.cpp --va 0x0040F560 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@MeleeGetHitDirectionCondition@@|vfunc_08@MeleeGetHitDirectionCondition@' --size 25

// MeleeGetHitDirectionCondition::vfunc_08 (0x0040F560, 25 bytes)

extern "C" int DAT_007B90C8[];

class MeleeGetHitDirectionCondition {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int MeleeGetHitDirectionCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B90C8[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeGetHitDirectionCondition::vfunc_03 (0x004100A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeGetHitDirectionCondition::vfunc_03 (0x004100A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F550(void);
extern "C" void __cdecl sub_006E9810(int);

class MeleeGetHitDirectionCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MeleeGetHitDirectionCondition* vfunc_03(int a1);
};

MeleeGetHitDirectionCondition* MeleeGetHitDirectionCondition::vfunc_03(int a1)
{
    sub_0040F550();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MeleeGetHitDirectionCondition::vfunc_15 (0x004100C0, 41 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns whether this object's value matches one looked up from a given object's linked record.
// ============================================================================
// bin: pc
// va: 0x004100C0
// what: Returns whether this object's value matches one looked up from a given object's linked record.
// tool: claude-haiku
extern "C" int __cdecl sub_00443A00(int a);

class Obj_004100C0
{
public:
    char m_pad00[0x1C];
    int m_Field1C;
};

class Obj2_004100C0
{
public:
    char m_pad00[0x150];
    int m_Field150;
};

class Class_004100C0
{
public:
    bool sub_004100C0(Obj_004100C0* a1, int a2);
    char m_pad00[0x10];
    int m_Field10;
};

bool Class_004100C0::sub_004100C0(Obj_004100C0* a1, int a2)
{
    bool r = false;
    if (a1) {
        Obj2_004100C0* p = (Obj2_004100C0*)sub_00443A00(a1->m_Field1C);
        r = (m_Field10 == p->m_Field150);
    }
    return r;
}

