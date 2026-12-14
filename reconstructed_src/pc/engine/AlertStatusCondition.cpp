// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AlertStatusCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AlertStatusCondition::vfunc_08 (0x0040FB40, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040FB40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040FB40.cpp --va 0x0040FB40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@AlertStatusCondition@@|vfunc_08@AlertStatusCondition@' --size 25

// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// AlertStatusCondition::vfunc_08 (0x0040FB40, 25 bytes)

extern "C" int DAT_007B912C[];

class AlertStatusCondition {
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

int AlertStatusCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B912C[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] AlertStatusCondition::vfunc_03 (0x00410600, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AlertStatusCondition::vfunc_03 (0x00410600, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040FAE0(void);
extern "C" void __cdecl sub_006E9810(int);

class AlertStatusCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AlertStatusCondition* vfunc_03(int a1);
};

AlertStatusCondition* AlertStatusCondition::vfunc_03(int a1)
{
    sub_0040FAE0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AlertStatusCondition::vfunc_15 (0x00410620, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the stored value equals the lookup result for the given object's type name.
// ============================================================================
// bin: pc
// va: 0x00410620
// what: Returns true when the stored value equals the lookup result for the given object's type name.
// how: read
// tool: gemini-4 (high effort)
extern "C" const char* DAT_007B9130[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_006683B0(const char*);

class Class_00410620
{
public:
    bool sub_00410620(int a1, int a2);
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

bool Class_00410620::sub_00410620(int a1, int a2)
{
    bool res = false;
    if (a1) {
        int t = sub_00443A00(*(int*)(a1 + 0x1C));
        if (t) {
            int idx = *(int*)(t + 0xAC);
            int v = m_Field10;
            res = (v == sub_006683B0(DAT_007B9130[idx]));
        }
    }
    return res;
}

