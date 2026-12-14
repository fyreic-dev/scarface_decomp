// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ExplosionTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExplosionTemplate::vfunc_00 (0x00616090, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ExplosionTemplate::vfunc_00 (0x00616090, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082CF50[];

class ExplosionTemplate
{
public:
    virtual void* vfunc_00();
};

void* ExplosionTemplate::vfunc_00()
{
    return DAT_0082CF50;
}

// ============================================================================
// [VERIFIED] ExplosionTemplate::vfunc_01 (0x00616260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ExplosionTemplate::vfunc_01 (0x00616260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006160A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ExplosionTemplate
{
public:
    virtual void vfunc_00();
    virtual ExplosionTemplate* vfunc_01(int a1);
};

ExplosionTemplate* ExplosionTemplate::vfunc_01(int a1)
{
    sub_006160A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ExplosionTemplate::vfunc_11 (0x00616280, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00616280.cpp --va 0x00616280 --bin pc --match 'vfunc_11@ExplosionTemplate@@|vfunc_11@ExplosionTemplate@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00616280
// unit: same source as xb 0x001FBC80 (ExplosionTemplate::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as ExplosionTemplate::vfunc_12 (Proto 0x001C0790), which was matched first;
// its addresses and names were swapped for this function's.

// ExplosionTemplate::vfunc_11 (Proto 0x001FBC80, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006161B0(void);

class ExplosionTemplate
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
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
};

void ExplosionTemplate::vfunc_11()
{
    if (m_Field22) {
        sub_006161B0();
        m_Field22 = false;
    }
}

// ============================================================================
// [VERIFIED] ExplosionTemplate::vfunc_04 (0x00616470, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00616470.cpp --va 0x00616470 --bin pc --match 'vfunc_04@ExplosionTemplate@@|vfunc_04@ExplosionTemplate@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00616470
// unit: same source as xb 0x001FBE20 (ExplosionTemplate::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as ExplosionTemplate::vfunc_05 (Proto 0x001C0930), which was matched first;
// its addresses and names were swapped for this function's.

// ExplosionTemplate::vfunc_04 (Proto 0x001FBE20, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field28
{
    void sub_00434880();
};

extern "C" void __stdcall sub_004444D0(int);

class ExplosionTemplate
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_006161B0();
    void sub_006162A0();
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
    char m_pad23[0x5];
    Field28 m_Field28; // +0x28
};

void ExplosionTemplate::vfunc_04(int a1)
{
    sub_004444D0(a1);
    m_Field28.sub_00434880();
    if (m_Field22) {
        sub_006161B0();
        sub_006162A0();
    }
}

// ============================================================================
// [VERIFIED] ExplosionTemplate::vfunc_10 (0x006164A0, 68 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006164A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006164A0.cpp --va 0x006164A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@ExplosionTemplate@@|vfunc_10@ExplosionTemplate@' --size 68

// unit: same source as xb 0x001FBE50 (ExplosionTemplate::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// ExplosionTemplate::vfunc_10 (0x001FBE50, 69 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field28 {
    int sub_004347F0();
};

class ExplosionTemplate {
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
    void sub_006162A0();
    char m_pad04[0x1C];
    short m_Field20; // +0x20
    bool m_Field22;  // +0x22
    char m_pad23[0x5];
    Field28 m_Field28; // +0x28
    char m_pad29[0x33];
    int m_Field5C; // +0x5C
    char m_pad60[0x24];
    int m_Field84; // +0x84
};

struct Unk_006164A0_2 {
    unsigned char unk00; /* off 0x0 */
};

void ExplosionTemplate::vfunc_10() {
    Unk_006164A0_2 *value;

    if (m_Field22) {
        return;
    }
    value = (Unk_006164A0_2 *)m_Field84;
    if (!value || !value->unk00) {
        value = (Unk_006164A0_2 *)m_Field5C;
    }
    if (!value || !value->unk00) {
        if (m_Field20 < 0 && (unsigned char)m_Field28.sub_004347F0()) {
            return;
        }
    }
    sub_006162A0();
    m_Field22 = true;
}

