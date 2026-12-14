// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DirectionalGetHitCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DirectionalGetHitCondition::vfunc_08 (0x0040F4C0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F4C0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F4C0.cpp --va 0x0040F4C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@DirectionalGetHitCondition@@|vfunc_08@DirectionalGetHitCondition@' --size 25

// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// DirectionalGetHitCondition::vfunc_08 (0x0040F4C0, 25 bytes)

extern "C" int DAT_007B9098[];

class DirectionalGetHitCondition {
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

int DirectionalGetHitCondition::vfunc_08(int arg0) {
    int result = 0;

    if (arg0 >= 0 && (unsigned int)arg0 < 1) {
        result = DAT_007B9098[arg0];
    }
    return result;
}

// ============================================================================
// [VERIFIED] DirectionalGetHitCondition::vfunc_03 (0x0040FF60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DirectionalGetHitCondition::vfunc_03 (0x0040FF60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F4B0(void);
extern "C" void __cdecl sub_006E9810(int);

class DirectionalGetHitCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DirectionalGetHitCondition* vfunc_03(int a1);
};

DirectionalGetHitCondition* DirectionalGetHitCondition::vfunc_03(int a1)
{
    sub_0040F4B0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] DirectionalGetHitCondition::vfunc_15 (0x0040FF80, 53 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Finds an object by its key and passes this object's stored value to it, returning whether that worked.
// ============================================================================
// bin: pc
// va: 0x0040FF80
// what: Finds an object by its key and passes this object's stored value to it, returning whether that worked.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// Same machine code as sub_000E8370 (0x000E8370), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Looks up the object's key and, when found, hands the object's value to it, returning whether that worked.
// origin-tool: Claude Opus 5.5 (transplanted from xb:0x00159200, nearest by portal/tools/similar.py)
// sub_0040FF80 (0x0040FF80, 53 bytes)

struct Object
{
    bool sub_005718B0(int);
};

extern "C" int __cdecl sub_00443A00(int);

class Class_0040FF80
{
public:
    bool sub_0040FF80(int a1, int a2);
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

// Looks the key up and gives the value to the found object; false when there is no key or no object.
bool Class_0040FF80::sub_0040FF80(int a1, int a2)
{
    bool result = false;
    if (a1) {
        int found = sub_00443A00(*(int*)(a1 + 28));
        if (found) {
            result = ((Object*)found)->sub_005718B0(m_Field10);
        }
    }
    return result;
}

