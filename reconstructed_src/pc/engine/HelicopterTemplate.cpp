// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/HelicopterTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HelicopterTemplate::vfunc_00 (0x0061CCA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HelicopterTemplate::vfunc_00 (0x0061CCA0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D65C[];

class HelicopterTemplate
{
public:
    virtual void* vfunc_00();
};

void* HelicopterTemplate::vfunc_00()
{
    return DAT_0082D65C;
}

// ============================================================================
// [VERIFIED] HelicopterTemplate::vfunc_01 (0x0061CCC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HelicopterTemplate::vfunc_01 (0x0061CCC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0061CCB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HelicopterTemplate
{
public:
    virtual void vfunc_00();
    virtual HelicopterTemplate* vfunc_01(int a1);
};

HelicopterTemplate* HelicopterTemplate::vfunc_01(int a1)
{
    sub_0061CCB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HelicopterTemplate::vfunc_04 (0x0061CCE0, 89 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Refreshes two cached result fields from handle lookups, each offset by 112 when found, and returns the second.
// ============================================================================
// bin: pc
// va: 0x0061CCE0
// what: Refreshes two cached result fields from handle lookups, each offset by 112 when found, and returns the second.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0061CCE0.cpp --va 0x0061CCE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@HelicopterTemplate@@|vfunc_04@HelicopterTemplate@' --size 89

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __stdcall sub_0062E510(int);

class Class_0061CCE0 {
  public:
    int sub_0061CCE0(int arg0);
    char m_pad00[0x94]; /* off 0x0 */
    int m_Field94;      // +0x94
    int m_Field98;      // +0x98
    char m_pad9C[0x50]; /* off 0x9C */
    int m_FieldEC;      // +0xEC
    int m_FieldF0;      // +0xF0
};

int Class_0061CCE0::sub_0061CCE0(int arg0) {
    int result;

    result = arg0;
    sub_0062E510(arg0);
    result = sub_00443A00(m_Field94);
    if (result) {
        result += 112;
    } else {
        result = 0;
    }
    m_FieldEC = result;
    result = sub_00443A00(m_Field98);
    if (result) {
        result += 112;
    } else {
        result = 0;
    }
    m_FieldF0 = result;
    return result;
}

