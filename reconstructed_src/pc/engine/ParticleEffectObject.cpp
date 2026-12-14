// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParticleEffectObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ParticleEffectObject::vfunc_00 (0x005EABD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ParticleEffectObject::vfunc_00 (0x005EABD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B014[];

class ParticleEffectObject
{
public:
    virtual void* vfunc_00();
};

void* ParticleEffectObject::vfunc_00()
{
    return DAT_0082B014;
}

// ============================================================================
// [VERIFIED] ParticleEffectObject::vfunc_04 (0x005EABE0, 141 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005EABE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005EABE0.cpp --va 0x005EABE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@ParticleEffectObject@@|vfunc_04@ParticleEffectObject@' --size 141

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005EABE0 (PC 0x005EABE0, 141 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D9BB0[];
extern "C" void __stdcall sub_004430D0(int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" void __cdecl sub_00462340(int);
extern "C" int __cdecl sub_00465840(int, int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_005EABE0_2 {
    char pad_00[0x28]; /* off 0x0 */
    int unk28;         /* off 0x28 */
    int unk2c;         /* off 0x2c */
};

class Class_005EABE0 {
  public:
    void sub_005EABE0(int a1);
    char m_pad00[0xA5];
    unsigned char m_FieldA5; // +0xA5
    char m_padA6[0x2];
    int m_FieldA8; // +0xA8
    char m_padAC[0x4];
    int m_FieldB0; // +0xB0
};

void Class_005EABE0::sub_005EABE0(int a1) {
    sub_004430D0(a1);
    int value = 0;
    if (m_FieldB0) {
        value = sub_007027CC(sub_00444540(m_FieldB0, 0), 0, (int)DAT_007B8C70, (int)DAT_007D9BB0, 0);
    }
    if (m_FieldA8 != 0 && (m_FieldA5 & 1)) {
        sub_00462340((int)(&m_FieldA8));
        m_FieldA8 = 0;
    }
    if (value != 0 && m_FieldA8 == 0) {
        Unk_005EABE0_2 *obj = (Unk_005EABE0_2 *)value;
        int ptr = sub_00465840(obj->unk28, obj->unk2c, 1);
        m_FieldA5 |= 2;
        m_FieldA8 = ptr;
    }
}

// ============================================================================
// [VERIFIED] ParticleEffectObject::vfunc_01 (0x005EAD00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ParticleEffectObject::vfunc_01 (0x005EAD00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EABC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ParticleEffectObject
{
public:
    virtual void vfunc_00();
    virtual ParticleEffectObject* vfunc_01(int a1);
};

ParticleEffectObject* ParticleEffectObject::vfunc_01(int a1)
{
    sub_005EABC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

