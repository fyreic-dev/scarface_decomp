// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericAnimation.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericAnimation::vfunc_01 (0x005DB140, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, advances a timer by a step value; at the threshold it snaps to the end value and disables, else interpolates.
// ============================================================================
// bin: pc
// va: 0x005DB140
// what: When enabled, advances a timer by a step value; at the threshold it snaps to the end value and disables, else interpolates.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_005DB140.cpp --va 0x005DB140 --bin pc --match 'sub_005DB140' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x001C55E0 (sub_001C55E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_005DB140 (0x001C55E0, 96 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005DB140 {
    char pad_00[0x8]; /* off 0x0 */
    float unk08;      /* off 0x8 */
};

class Class_005DB140 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    void sub_005DB140(int a1);
    char m_pad04[0x4];
    float m_Field08; // +0x08
    float m_Field0C; // +0x0C
    float m_Field10; // +0x10
    float m_Field14; // +0x14
    float m_Field18; // +0x18
    bool m_Field1C;  // +0x1C
    char m_pad1D[0x3];
    int m_Field20; // +0x20
};

void Class_005DB140::sub_005DB140(int a1) {
    float value;

    if (m_Field1C) {
        value = ((Unk_005DB140 *)a1)->unk08 + m_Field18;
        m_Field18 = value;
        if (value >= m_Field14) {
            m_Field08 = m_Field10;
            m_Field18 = 0.0f;
            m_Field1C = false;
        } else if (m_Field20 == 0) {
            m_Field08 = ((m_Field10 - m_Field0C) * (value / m_Field14)) + m_Field0C;
        }
        vfunc_04();
    }
}

// ============================================================================
// [VERIFIED] GenericAnimation::vfunc_02 (0x005DB1A0, 46 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the two saved values to one of them, clears a counter, and marks this object as updated.
// ============================================================================
// bin: pc
// va: 0x005DB1A0
// what: Sets the two saved values to one of them, clears a counter, and marks this object as updated.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DB1A0.cpp --va 0x005DB1A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@GenericAnimation@@|vfunc_02@GenericAnimation@' --size 46

// unit: byte twin of xb 0x001C5350 (sub_001C5350): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_005DB1A0 (0x001C5350, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_005DB1A0 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    void sub_005DB1A0(bool a1);
    char m_pad04[0x4];
    float m_Field08; // +0x08
    float m_Field0C; // +0x0C
    char m_pad10[0x8];
    int m_Field18;  // +0x18
    bool m_Field1C; // +0x1C
};

void Class_005DB1A0::sub_005DB1A0(bool a1) {
    float value;

    m_Field18 = 0;
    if (a1) {
        value = m_Field08;
    } else {
        value = m_Field0C;
    }
    m_Field0C = value;
    m_Field08 = value;
    vfunc_04();
    m_Field1C = true;
}

// ============================================================================
// [VERIFIED] GenericAnimation::vfunc_03 (0x005DB1D0, 18 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005DB1D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DB1D0.cpp --va 0x005DB1D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@GenericAnimation@@|vfunc_03@GenericAnimation@' --size 18

// unit: same source as xb 0x001C4A60 (GenericAnimation::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericAnimation::vfunc_03 (0x001C4A60, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericAnimation {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    char m_pad04[0x4];
    int m_Field08; // +0x08
    char m_pad0C[0x4];
    int m_Field10; // +0x10
    char m_pad14[0x4];
    float m_Field18; // +0x18
};

void GenericAnimation::vfunc_03() {
    int value;

    value = m_Field10;
    m_Field18 = 0.0f;
    m_Field08 = value;
    vfunc_04();
}

// ============================================================================
// [VERIFIED] GenericAnimation::vfunc_00 (0x005DBCB0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundSequenceLoader::vfunc_03 (0x00065190), which was matched first;
// its addresses and names were swapped for this function's.
// GenericAnimation::vfunc_00 (0x005DBCB0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00756DD4[];
extern "C" void __cdecl sub_0043CE70(int);

class GenericAnimation
{
public:
    virtual GenericAnimation* vfunc_00(int a1);
};

GenericAnimation* GenericAnimation::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00756DD4;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

