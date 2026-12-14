// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConversationTypeCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConversationTypeCondition::vfunc_08 (0x0040FA70, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040FA70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040FA70.cpp --va 0x0040FA70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@ConversationTypeCondition@@|vfunc_08@ConversationTypeCondition@' --size 25

// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// ConversationTypeCondition::vfunc_08 (0x0040FA70, 25 bytes)

extern "C" int DAT_007B9128[];

class ConversationTypeCondition {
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

int ConversationTypeCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B9128[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] ConversationTypeCondition::vfunc_03 (0x004105A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ConversationTypeCondition::vfunc_03 (0x004105A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040FA10(void);
extern "C" void __cdecl sub_006E9810(int);

class ConversationTypeCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ConversationTypeCondition* vfunc_03(int a1);
};

ConversationTypeCondition* ConversationTypeCondition::vfunc_03(int a1)
{
    sub_0040FA10();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ConversationTypeCondition::vfunc_15 (0x004105C0, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004105C0
// what: Whether the character the object given points at (its handle at +0x1C, LookUpHandle) is having a
// what: conversation of the kind this condition holds (+0x10, 0x00572180). False when there is none.
// tool: Claude Opus 5.5

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class Class_004105C0_Character
{
public:
    bool sub_00572180(void* kind);
};

struct Class_004105C0_Object
{
    char m_Pad00[0x1C];
    unsigned int m_Handle;  // +0x1C
};

class ConversationTypeCondition
{
public:
    bool sub_004105C0(Class_004105C0_Object* object, int a2);
    char m_Pad00[0x10];
    char m_Kind[4];         // +0x10
};

bool ConversationTypeCondition::sub_004105C0(Class_004105C0_Object* object, int a2)
{
    bool result = false;
    if (object) {
        Class_004105C0_Character* character = (Class_004105C0_Character*)sub_00443A00(object->m_Handle);
        if (character) {
            result = character->sub_00572180(m_Kind);
        }
    }
    return result;
}

