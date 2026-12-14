// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PositionObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PositionObject::vfunc_00 (0x00443240, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PositionObject::vfunc_00 (0x00443240, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F2AC[];

class PositionObject
{
public:
    virtual void* vfunc_00();
};

void* PositionObject::vfunc_00()
{
    return DAT_0080F2AC;
}

// ============================================================================
// [VERIFIED] PositionObject::vfunc_01 (0x00443250, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PositionObject::vfunc_01 (0x00443250, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00443230(void);
extern "C" void __cdecl sub_0043CE70(int);

class PositionObject
{
public:
    virtual void vfunc_00();
    virtual PositionObject* vfunc_01(int a1);
};

PositionObject* PositionObject::vfunc_01(int a1)
{
    sub_00443230();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PositionObject::vfunc_29 (0x00443320, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00443320
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00443320.cpp --va 0x00443320 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@PositionObject@@|vfunc_29@PositionObject@' --size 24

// unit: byte twin of xb 0x0002A6B0 (PositionObject::vfunc_29): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PositionObject::vfunc_29 (0x0002A6B0, 24 bytes)

struct Unk_00443320 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class PositionObject {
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual int vfunc_29(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
    int m_Field28; // +0x28
};

int PositionObject::vfunc_29(int a1) {
    Unk_00443320 *ptr;
    int result;

    ptr = (Unk_00443320 *)a1;
    m_Field20 = ptr->unk00;
    m_Field24 = ptr->unk04;
    result = ptr->unk08;
    m_Field28 = result;
    return result;
}

