// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISRenderableAnimationAction.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISRenderableAnimationAction::vfunc_03 (0x00590E30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISRenderableAnimationAction::vfunc_03 (0x00590E30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058F8B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISRenderableAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISRenderableAnimationAction* vfunc_03(int a1);
};

NISRenderableAnimationAction* NISRenderableAnimationAction::vfunc_03(int a1)
{
    sub_0058F8B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISRenderableAnimationAction::vfunc_07 (0x00592B80, 252 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up the animation resource, sets up the renderable and starts the action if the required data is available.
// ============================================================================
// bin: pc
// va: 0x00592B80
// what: Looks up the animation resource, sets up the renderable and starts the action if the required data is available.
// tool: Portal starter, checked by OpenAI Codex GPT-6

// verify: python portal/verify.py x --match '?vfunc_07@NISRenderableAnimationAction@@'
// NISRenderableAnimationAction::vfunc_07 (PC 0x00592B80, 252 bytes)
// Names and types inferred from the disassembly are provisional.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field14
{
    void sub_0066DB60(int);
};

struct Object
{
    virtual void vfunc_00();
    int sub_0043DF90(int);
    int sub_0043E020();
    void sub_006608C0();
    void sub_006614D0(int, int);
};

extern "C" int DAT_0080ECF4;
void __cdecl sub_00462370(int, int);
int __cdecl sub_00463440(int);
int __cdecl sub_006E97D0(int);

class Class_006E9810
{
public:
    static void* operator new(unsigned int n) { return (void*)sub_006E97D0(n); }
    static void operator delete(void* p);
};

class Class_0066D200 : public Class_006E9810
{
public:
    Class_0066D200();
    char m_pad00[0x3C];
};

class NISRenderableAnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07(int a1);
    bool sub_00592510();
    char m_pad04[0x4];
    int m_Field08; // +0x08
    char m_pad0C[0x4];
    int m_Field10; // +0x10
    Field14* m_Field14; // +0x14
};

bool NISRenderableAnimationAction::vfunc_07(int a1)
{
    char local_4C[64];
    int r_eax, r_edi, t11;

    r_eax = m_Field08;
    r_eax += 20;
    r_eax = ((Object*)DAT_0080ECF4)->sub_0043DF90(r_eax);
    m_Field10 = r_eax;
    if (!r_eax) {
        return false;
    }
    r_eax = sub_00463440(r_eax);
    r_edi = r_eax;
    if (!r_edi) {
        return false;
    }
    r_eax = (int)(new Class_0066D200());
    m_Field14 = (Field14*)r_eax;
    if (r_eax) {
        ((Object*)r_eax)->vfunc_00();
        m_Field14->sub_0066DB60(r_edi);
    }
    ((Object*)((int)(&local_4C)))->sub_006608C0();
    r_eax = ((Object*)DAT_0080ECF4)->sub_0043E020();
    t11 = r_eax;
    r_eax = (int)(&local_4C);
    ((Object*)r_eax)->sub_006614D0(r_eax, t11);
    sub_00462370(m_Field10, (int)(&local_4C));
    return sub_00592510();
}

