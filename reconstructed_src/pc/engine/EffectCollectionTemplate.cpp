// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/EffectCollectionTemplate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] EffectCollectionTemplate::vfunc_00 (0x00630BF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// EffectCollectionTemplate::vfunc_00 (0x00630BF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E13C[];

class EffectCollectionTemplate
{
public:
    virtual void* vfunc_00();
};

void* EffectCollectionTemplate::vfunc_00()
{
    return DAT_0082E13C;
}

// ============================================================================
// [VERIFIED] EffectCollectionTemplate::vfunc_11 (0x00630C80, 38 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00630C80
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00630C80.cpp --va 0x00630C80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@EffectCollectionTemplate@@|vfunc_11@EffectCollectionTemplate@' --size 38

// Same machine code as EffectCollectionTemplate::vfunc_12 (Proto 0x001D7090), which was matched first;
// its addresses and names were swapped for this function's.
// EffectCollectionTemplate::vfunc_11 (Proto 0x00630C80, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0067BFD0(int);
    void sub_0067CF20();
};

extern "C" int __cdecl sub_0067BA30(void);

class EffectCollectionTemplate {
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
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
};

void EffectCollectionTemplate::vfunc_11() {
    int value;

    value = sub_0067BA30();
    if (value) {
        ((Object *)value)->sub_0067CF20();
        ((Object *)value)->sub_0067BFD0(0);
    }
    m_Field22 = false;
}

// ============================================================================
// [VERIFIED] EffectCollectionTemplate::vfunc_01 (0x00630E40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// EffectCollectionTemplate::vfunc_01 (0x00630E40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00630C00(void);
extern "C" void __cdecl sub_0043CE70(int);

class EffectCollectionTemplate
{
public:
    virtual void vfunc_00();
    virtual EffectCollectionTemplate* vfunc_01(int a1);
};

EffectCollectionTemplate* EffectCollectionTemplate::vfunc_01(int a1)
{
    sub_00630C00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] EffectCollectionTemplate::vfunc_10 (0x00630E60, 64 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Marks this entry as set and, if the manager exists, forwards its looked-up code, announcing the name first when present.
// ============================================================================
// bin: pc
// va: 0x00630E60
// what: Marks this entry as set and, if the manager exists, forwards its looked-up code, announcing the name first when present.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00630E60.cpp --va 0x00630E60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@EffectCollectionTemplate@@|vfunc_10@EffectCollectionTemplate@' --size 64

class Class_0067BFD0
{
public:
    void sub_0067BFD0(int);
};

extern "C" int __cdecl sub_0047E700(unsigned short);
extern "C" void __cdecl sub_0047E710(const char*);
extern "C" Class_0067BFD0* __cdecl sub_0067BA30(void);

class Class_00630E60
{
public:
    void sub_00630E60();
    char m_pad00[0x20];
    unsigned short m_Field20; // +0x20
    bool m_Field22;           // +0x22
    char m_pad23[0x1];
    const char* m_Field24;    // +0x24
};

void Class_00630E60::sub_00630E60()
{
    m_Field22 = true;
    Class_0067BFD0* obj = sub_0067BA30();
    if (obj) {
        if (m_Field24 && *m_Field24) {
            sub_0047E710(m_Field24);
        }
        unsigned short s = m_Field20;
        obj->sub_0067BFD0(sub_0047E700(s));
    }
}

