// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RCObject.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] RCObject::vfunc_39 (0x004434E0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004434E0.cpp --va 0x004434E0 --bin pc --match 'vfunc_39@RCObject@@|vfunc_39@RCObject@'
// bin: pc
// va: 0x004434E0
// unit: byte twin of xb 0x0002A7C0 (RCObject::vfunc_39): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// RCObject::vfunc_39 (0x0002A7C0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class RCObject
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
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual int vfunc_39();
    char m_pad04[0xA4];
    int m_FieldA8; // +0xA8
};

int RCObject::vfunc_39()
{
    return m_FieldA8;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_00 (0x004434F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// RCObject::vfunc_00 (0x004434F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F330[];

class RCObject
{
public:
    virtual void* vfunc_00();
};

void* RCObject::vfunc_00()
{
    return DAT_0080F330;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_01 (0x00443560, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// RCObject::vfunc_01 (0x00443560, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00443450(void);
extern "C" void __cdecl sub_0043CE70(int);

class RCObject
{
public:
    virtual void vfunc_00();
    virtual RCObject* vfunc_01(int a1);
};

RCObject* RCObject::vfunc_01(int a1)
{
    sub_00443450();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_29 (0x00443580, 74 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00443580
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00443580.cpp --va 0x00443580 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@RCObject@@|vfunc_29@RCObject@' --size 74

// unit: byte twin of xb 0x0002A880 (RCObject::vfunc_29): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00443580 {
    char pad_00[0x34]; /* off 0x00 */
    int unk34;         /* off 0x34 */
    char pad_38[0x2C]; /* off 0x38 */
    int unk64;         /* off 0x64 */
    int unk68;         /* off 0x68 */
    int unk6C;         /* off 0x6C */
    char pad_70[0x38]; /* off 0x70 */
    int unkA8;         /* off 0xA8 */
    int unkAC;         /* off 0xAC */
};

struct Unk_00443580_2 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
};

extern "C" int __cdecl sub_00420870(int, int);
extern "C" void __cdecl sub_00462370(int, int);

class RCObject {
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
};

int RCObject::vfunc_29(int a1) {
    Unk_00443580 *self = (Unk_00443580 *)this;
    Unk_00443580_2 *ptr = (Unk_00443580_2 *)a1;
    int result;

    self->unk64 = ptr->unk00;
    self->unk68 = ptr->unk04;
    self->unk6C = ptr->unk08;
    if (self->unkA8) {
        sub_00462370(self->unkA8, (int)&self->unk34);
    }
    result = self->unkAC;
    if (result) {
        result = sub_00420870(result, (int)&self->unk34);
    }
    return result;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_30 (0x004435D0, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004435D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004435D0.cpp --va 0x004435D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@RCObject@@|vfunc_30@RCObject@' --size 63

// Same machine code as RCObject::vfunc_30 (0x0002A8D0), which was matched first;
// its addresses and names were swapped for this function's.
// RCObject::vfunc_30 (0x004435D0, 63 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00420870(int, int);
extern "C" void __stdcall sub_00442160(int);
extern "C" void __cdecl sub_00462370(int, int);

class RCObject {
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
    virtual void vfunc_29();
    virtual int vfunc_30(int a1);
};

struct Unk_004435D0 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
    char pad_38[0x70]; /* off 0x38 */
    int unkA8;         /* off 0xA8 */
    int unkAC;         /* off 0xAC */
};

int RCObject::vfunc_30(int a1) {
    Unk_004435D0 *self = (Unk_004435D0 *)this;
    int value;

    sub_00442160(a1);
    value = self->unkA8;
    if (value) {
        sub_00462370(value, (int)&self->unk34);
    }
    value = self->unkAC;
    if (value) {
        value = sub_00420870(value, (int)&self->unk34);
    }
    return value;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_32 (0x00443610, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00443610
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00443610.cpp --va 0x00443610 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@RCObject@@|vfunc_32@RCObject@' --size 63

// Same machine code as RCObject::vfunc_30 (0x0002A8D0), which was matched first;
// its addresses and names were swapped for this function's.
// RCObject::vfunc_32 (0x00443610, 63 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00420870(int, int);
extern "C" void __stdcall sub_00442090(int);
extern "C" void __cdecl sub_00462370(int, int);

class RCObject {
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
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual int vfunc_32(int a1);
};

struct Unk_00443610 {
    char pad_00[0x34]; /* off 0x0 */
    int unk34;         /* off 0x34 */
    char pad_38[0x70]; /* off 0x38 */
    int unkA8;         /* off 0xA8 */
    int unkAC;         /* off 0xAC */
};

int RCObject::vfunc_32(int a1) {
    Unk_00443610 *self = (Unk_00443610 *)this;
    int value;

    sub_00442090(a1);
    value = self->unkA8;
    if (value) {
        sub_00462370(value, (int)&self->unk34);
    }
    value = self->unkAC;
    if (value) {
        value = sub_00420870(value, (int)&self->unk34);
    }
    return value;
}

// ============================================================================
// [VERIFIED] RCObject::vfunc_40 (0x0069EBB0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069EBB0.cpp --va 0x0069EBB0 --bin pc --match 'vfunc_40@RCObject@@|vfunc_40@RCObject@'
// bin: pc
// va: 0x0069EBB0
// unit: byte twin of xb 0x0002A7D0 (RCObject::vfunc_40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// RCObject::vfunc_40 (0x0002A7D0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class RCObject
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
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual int vfunc_40();
    char m_pad04[0xA8];
    int m_FieldAC; // +0xAC
};

int RCObject::vfunc_40()
{
    return m_FieldAC;
}

