// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISPackage.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISPackage::vfunc_00 (0x0043FDA0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds 1 to the 4-byte member at +0x94.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0043FDA0.cpp --va 0x0043FDA0 --bin pc --match sub_0043FDA0
// bin: pc
// va: 0x0043FDA0
// what: Adds 1 to the 4-byte member at +0x94.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0043FDA0
{
public:
    char m_Pad00[0x94];
    int m_Field94;
    void sub_0043FDA0();
};

void Class_0043FDA0::sub_0043FDA0()
{
    m_Field94 += 1;
}

// ============================================================================
// [VERIFIED] NISPackage::vfunc_01 (0x0043FDB0, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043FDB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043FDB0.cpp --va 0x0043FDB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@NISPackage@@|vfunc_01@NISPackage@' --size 29

// unit: same source as xb 0x000CD8D0 (NISPackage::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// NISPackage::vfunc_01 (0x000CD8D0, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0043FDB0 {
    void **vtable;     /* off 0x0 */
    char pad_04[0x90]; /* off 0x4 */
    int unk94;         /* off 0x94 */
};

class NISPackage {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void NISPackage::vfunc_01() {
    Unk_0043FDB0 *self;
    int value;

    self = (Unk_0043FDB0 *)this;
    value = self->unk94;
    if (value < 2) {
        ((int(__stdcall *)(int))self->vtable[3])(1);
        return;
    }
    value -= 1;
    self->unk94 = value;
}

// ============================================================================
// [VERIFIED] NISPackage::vfunc_02 (0x0043FDD0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0043FDD0.cpp --va 0x0043FDD0 --bin pc --match 'vfunc_02@NISPackage@@|vfunc_02@NISPackage@'
// bin: pc
// va: 0x0043FDD0
// unit: byte twin of xb 0x000CD8F0 (NISPackage::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// NISPackage::vfunc_02 (0x000CD8F0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class NISPackage
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x90];
    int m_Field94; // +0x94
};

int NISPackage::vfunc_02()
{
    return m_Field94;
}

// ============================================================================
// [VERIFIED] NISPackage::vfunc_03 (0x004406A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISPackage::vfunc_03 (0x004406A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004404D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISPackage
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISPackage* vfunc_03(int a1);
};

NISPackage* NISPackage::vfunc_03(int a1)
{
    sub_004404D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

