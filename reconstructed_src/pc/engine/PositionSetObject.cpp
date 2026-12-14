// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PositionSetObject.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_23 (0x00443270, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PositionSetObject::vfunc_23 (0x0002A600), which was matched first;
// its addresses and names were swapped for this function's.
// PositionSetObject::vfunc_23 (0x00443270, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445890(int, int, int, int);

class PositionSetObject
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
    virtual void vfunc_23(int a1);
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

void PositionSetObject::vfunc_23(int a1)
{
    sub_00445890((int)this, a1, (int)(&m_Field2C), 2);
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_24 (0x00443290, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PositionSetObject::vfunc_23 (0x0002A600), which was matched first;
// its addresses and names were swapped for this function's.
// PositionSetObject::vfunc_24 (0x00443290, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004458D0(int, int, int, int);

class PositionSetObject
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
    virtual void vfunc_24(int a1);
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

void PositionSetObject::vfunc_24(int a1)
{
    sub_004458D0((int)this, a1, (int)(&m_Field2C), 2);
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_25 (0x004432B0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004432B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004432B0.cpp --va 0x004432B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_25@PositionSetObject@@|vfunc_25@PositionSetObject@' --size 41

// unit: byte twin of xb 0x0002A640 (PositionSetObject::vfunc_25): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

extern "C" int __cdecl sub_004439C0(void);
extern "C" bool __cdecl sub_00445920(int, int *, int);

struct Unk_004432B0 {
    char pad_00[0x2C]; /* off 0x00 */
    int unk2C;         /* off 0x2C */
};

class PositionSetObject {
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
    virtual bool vfunc_25(int a1);
};

bool PositionSetObject::vfunc_25(int arg0) {
    Unk_004432B0 *self = (Unk_004432B0 *)this;

    if (sub_004439C0() == arg0) {
        return true;
    }
    return sub_00445920(arg0, &self->unk2C, 2);
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_26 (0x004432E0, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004432E0.cpp --va 0x004432E0 --bin pc --match 'vfunc_26@PositionSetObject@@|vfunc_26@PositionSetObject@'
// bin: pc
// va: 0x004432E0
// unit: byte twin of xb 0x0002A670 (PositionSetObject::vfunc_26): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PositionSetObject::vfunc_26 (0x0002A670, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445720(int, int);

class PositionSetObject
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
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

void PositionSetObject::vfunc_26()
{
    sub_00445720((int)this, (int)(&m_Field2C));
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_27 (0x004432F0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004432F0.cpp --va 0x004432F0 --bin pc --match 'vfunc_27@PositionSetObject@@|vfunc_27@PositionSetObject@'
// bin: pc
// va: 0x004432F0
// unit: byte twin of xb 0x0002A680 (PositionSetObject::vfunc_27): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PositionSetObject::vfunc_27 (0x0002A680, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445760(int, int);

class PositionSetObject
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
};

void PositionSetObject::vfunc_27()
{
    sub_00445760((int)this + 44, 2);
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_28 (0x00443300, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00443300.cpp --va 0x00443300 --bin pc --match 'vfunc_28@PositionSetObject@@|vfunc_28@PositionSetObject@'
// bin: pc
// va: 0x00443300
// unit: byte twin of xb 0x0002A690 (PositionSetObject::vfunc_28): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PositionSetObject::vfunc_28 (0x0002A690, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00445790(int, int, int);

class PositionSetObject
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
    virtual int vfunc_28(int a1);
};

int PositionSetObject::vfunc_28(int a1)
{
    return *(int*)sub_00445790(a1, (int)this + 44, 2);
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_00 (0x004433C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PositionSetObject::vfunc_00 (0x004433C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F304[];

class PositionSetObject
{
public:
    virtual void* vfunc_00();
};

void* PositionSetObject::vfunc_00()
{
    return DAT_0080F304;
}

// ============================================================================
// [VERIFIED] PositionSetObject::vfunc_01 (0x00443430, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PositionSetObject::vfunc_01 (0x00443430, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004433D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PositionSetObject
{
public:
    virtual void vfunc_00();
    virtual PositionSetObject* vfunc_01(int a1);
};

PositionSetObject* PositionSetObject::vfunc_01(int a1)
{
    sub_004433D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

