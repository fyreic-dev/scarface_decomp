// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAITask_TrafficCop.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_00 (0x00555560, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_TrafficCop::vfunc_00 (0x00555560, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824F2C[];

class CarAITask_TrafficCop
{
public:
    virtual void* vfunc_00();
};

void* CarAITask_TrafficCop::vfunc_00()
{
    return DAT_00824F2C;
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_32 (0x00555590, 120 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555590
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555590.cpp --va 0x00555590 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@CarAITask_TrafficCop@@|vfunc_32@CarAITask_TrafficCop@' --size 120

// unit: same source as xb 0x00146FB0 (CarAITask_TrafficCop::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// CarAITask_TrafficCop::vfunc_32 (0x00146FB0, 121 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    bool sub_00636510(int);
    int sub_00636650();
};

struct Unk_00555590_2 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    char pad_28[0x70]; /* off 0x28 */
    int unk98;         /* off 0x98 */
};

extern "C" int DAT_007CE0B8;
extern "C" int __cdecl sub_004028C0(int, int);
extern "C" int __cdecl sub_00443A00(int);

class CarAITask_TrafficCop {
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x4];
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
    char m_pad30[0x10];
    int m_Field40; // +0x40
};

void CarAITask_TrafficCop::vfunc_32() {
    Unk_00555590_2 *obj;
    int value;

    m_Field20 = 0;
    obj = (Unk_00555590_2 *)sub_00443A00(m_Field28);
    if (obj) {
        if (obj->unk98) {
            value = ((Object *)sub_00443A00(m_Field2C))->sub_00636650();
            if (value) {
                if (((Object *)value)->sub_00636510(0)) {
                    m_Field20 = DAT_007CE0B8;
                    if (sub_004028C0(m_Field40, 0)) {
                        obj->unk24 = m_Field40;
                        return;
                    }
                    m_Field40 = 0;
                }
            }
        }
    }
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_30 (0x00555610, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets state fields and copies a related value from a lookup chain, also storing a global timer value.
// ============================================================================
// bin: pc
// va: 0x00555610
// what: Resets state fields and copies a related value from a lookup chain, also storing a global timer value.
// tool: model not recorded
extern "C" void* DAT_00822af8;
extern "C" void* __cdecl sub_00443A00(int);

struct Mgr {
    void* sub_00636650();
    void* sub_00637370(int);
    void* sub_00574010();
    void* sub_004E8BE0();
    void* sub_005F4080();
};

struct Obj {
    char pad00[0x4c];
    int m4c;
};

struct Self {
    char pad00[0x2c];
    int m2c;
    char pad30[0x38 - 0x30];
    int m38;
    int m3c;
    char pad40[4];
    unsigned char m44;
    char pad45[3];
    int m48;
    int m4c;
};

extern "C" void __fastcall sub_00555610(Self* self, int unused)
{
    if (self->m38 != 6) {
        self->m38 = 0;
    }
    self->m44 = 0;
    self->m48 = 0;
    void* x = ((Mgr*)sub_00443A00((self->m2c)))->sub_00636650();
    void* y = ((Mgr*)x)->sub_00637370(0);
    if (y) {
        self->m4c = ((Obj*)(((Mgr*)y)->sub_00574010()))->m4c;
    } else {
        self->m4c = 0;
    }
    self->m3c = (int)((Mgr*)(((Mgr*)DAT_00822af8)->sub_004E8BE0()))->sub_005F4080();
}

// ============================================================================
// [VERIFIED] CarAITask_TrafficCop::vfunc_31 (0x00555670, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555670
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555670.cpp --va 0x00555670 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@CarAITask_TrafficCop@@|vfunc_31@CarAITask_TrafficCop@' --size 48

// Same machine code as CarAITask_TrafficCop::vfunc_31 (0x001470A0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_TrafficCop::vfunc_31 (0x00555670, 48 bytes)

struct Unk_00555670 {
    void sub_0054C210(int);
    char pad_00[0x24]; // +0x00
    int field_24;      // +0x24
};

extern "C" int __cdecl sub_00443A00(int);

class CarAITask_TrafficCop {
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
    char m_pad2C[0xC];
    int m_Field38; // +0x38
    char m_pad3C[0x8];
    bool m_Field44; // +0x44
};

void CarAITask_TrafficCop::vfunc_31() {
    Unk_00555670 *ptr;

    m_Field38 = 6;
    ptr = (Unk_00555670 *)sub_00443A00(m_Field28);
    if (ptr) {
        ptr->field_24 = 0;
        ptr->sub_0054C210(1);
    }
    m_Field44 = false;
}

