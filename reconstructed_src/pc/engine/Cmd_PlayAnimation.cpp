// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Cmd_PlayAnimation.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommands::Cmd_PlayAnimation::vfunc_01 (0x0053C640, 11 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0053C640
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0053C640.cpp --va 0x0053C640 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Cmd_PlayAnimation@AICommands@@|vfunc_01@Cmd_PlayAnimation@AICommands@' --size 11

// Same machine code as AICommands::Cmd_PlayAnimation::vfunc_01 (Proto 0x00112BE0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// AICommands::Cmd_PlayAnimation::vfunc_01 (Proto 0x0053C640, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace AICommands {

class Cmd_PlayAnimation {
  public:
    virtual void vfunc_00();
    virtual unsigned short vfunc_01(int a1, int a2);
    char m_pad04[0x10];
    unsigned short m_Field14; // +0x14
    unsigned short m_Field16; // +0x16
};

unsigned short Cmd_PlayAnimation::vfunc_01(int a1, int a2) {
    unsigned short result;

    result = m_Field14;
    m_Field16 = m_Field14;
    return result;
}

} // namespace AICommands

// ============================================================================
// [VERIFIED] AICommands::Cmd_PlayAnimation::vfunc_04 (0x0053C650, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommands::Cmd_PlayAnimation::vfunc_04 (Proto 0x00112BF0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0053C650
// what: 
// tool: the portal's starter code (no AI)

// AICommands::Cmd_PlayAnimation::vfunc_04 (Proto 0x0053C650, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace AICommands {

class Cmd_PlayAnimation
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1, int a2);
    char m_pad04[0x12];
    unsigned short m_Field16; // +0x16
};

int Cmd_PlayAnimation::vfunc_04(int a1, int a2)
{
    return !m_Field16;
}

}

// ============================================================================
// [VERIFIED] AICommands::Cmd_PlayAnimation::vfunc_06 (0x0053C660, 104 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Plays the animation identified by the stored id on the given character and stores its result.
// ============================================================================
// bin: pc
// va: 0x0053C660
// what: Plays the animation identified by the stored id on the given character and stores its result.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_0053C660.cpp --va 0x0053C660 --bin pc --match 'sub_0053C660'

class CharacterObject
{
public:
    int PlayAnimation(int, int, int);
};

class Class_006ECD80
{
public:
    Class_006ECD80(int a1);
    ~Class_006ECD80();
    int m_Field00;
};

class Class_0053C660
{
public:
    void sub_0053C660(int a1, CharacterObject* a2, int a3);
    char m_pad00[0x8];
    int m_Field08;
    int m_Field0C;
    int m_Field10;
};

void Class_0053C660::sub_0053C660(int a1, CharacterObject* a2, int a3)
{
    Class_006ECD80 slot(m_Field08);
    m_Field10 = a2->PlayAnimation((int)&slot, m_Field0C, 0);
}

// ============================================================================
// [VERIFIED] AICommands::Cmd_PlayAnimation::vfunc_07 (0x0053C6D0, 171 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the play-animation command: once the actor's animation time passes the stored mark, counts down the repeats and, while some remain, starts the animation
// ============================================================================
// bin: pc
// va: 0x0053C6D0
// what: Updates the play-animation command: once the actor's animation time passes the stored mark, counts down the repeats and, while some remain, starts the animation again.
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match ?vfunc_07@Cmd_PlayAnimation@AICommands@@

// An animation id, written under the names that carry its constructor's and destructor's addresses.
class Class_006ECD80_and_005E1BB0
{
public:
    Class_006ECD80_and_005E1BB0(int id);
    ~Class_006ECD80_and_005E1BB0();
    int m_Field00;
};

struct Class_00572250
{
    unsigned int sub_00572250();
    int sub_00576FC0(const Class_006ECD80_and_005E1BB0& id, int a2, int a3);
};

namespace AICommands {

class Cmd_PlayAnimation
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07(int a1, Class_00572250* actor, int a3);
    int m_Field04;
    int m_Field08;
    unsigned int m_Field0C;
    int m_Field10;
    short m_Field14;
    short m_Field16;
};

bool Cmd_PlayAnimation::vfunc_07(int a1, Class_00572250* actor, int a3)
{
    if (!m_Field10)
        return false;
    if (actor->sub_00572250() > m_Field0C) {
        if (m_Field16 > 0)
            m_Field16--;
        if (m_Field16 != 0) {
            Class_006ECD80_and_005E1BB0 id(m_Field08);
            m_Field10 = actor->sub_00576FC0(id, m_Field0C, 0);
        }
    }
    return true;
}

}

// ============================================================================
// [VERIFIED] AICommands::Cmd_PlayAnimation::vfunc_08 (0x0053C780, 40 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a pending flag on the argument object when its ID matches this object's stored ID.
// ============================================================================
// bin: pc
// va: 0x0053C780
// what: Clears a pending flag on the argument object when its ID matches this object's stored ID.
// tool: claude-haiku
struct B {
    int sub_00572250();
    void sub_00574990(int x);
};

struct Self {
    char pad_00[0xc];
    int m_0c;
    int m_10;
    void sub_0053C780(int a1, B* a2, int a3);
};

void Self::sub_0053C780(int a1, B* a2, int a3) {
    if (m_10) {
        if (a2->sub_00572250() == m_0c) {
            a2->sub_00574990(0);
        }
    }
}

