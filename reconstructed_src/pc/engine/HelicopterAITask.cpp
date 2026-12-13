// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/HelicopterAITask.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HelicopterAITask::vfunc_00 (0x00557DC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HelicopterAITask::vfunc_00 (0x00557DC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824FDC[];

class HelicopterAITask
{
public:
    virtual void* vfunc_00();
};

void* HelicopterAITask::vfunc_00()
{
    return DAT_00824FDC;
}

// ============================================================================
// [VERIFIED] HelicopterAITask::vfunc_32 (0x00557E10, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HelicopterAITask::vfunc_30 (Proto 0x0012CFD0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00557E10
// what: Stores 1000 in the helicopter task when its vehicle passes a check, otherwise stores zero.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_00443A00(...);
struct C_00636650 { int sub_00636650(); };
struct C_00637370 { int sub_00637370(unsigned int); };

extern "C" int __fastcall sub_00557E10(char* value, int unused)
{
    int value2 = *(int*)((char*)(int)value + 0x28);
    int ptr = (int)((C_00636650*)(int)sub_00443A00((unsigned int)value2))->sub_00636650();
    int result = (int)((C_00637370*)ptr)->sub_00637370((unsigned int)0) != 0 ? 1000 : 0;
    *(int*)((char*)(int)value + 0x20) = result;
    return result;
}

// ============================================================================
// [VERIFIED] HelicopterAITask::vfunc_30 (0x00557E40, 76 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies this object's timing values into the linked object, including a value read from a second linked object.
// ============================================================================
// bin: pc
// va: 0x00557E40
// what: Copies this object's timing values into the linked object, including a value read from a second linked object.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_00557E40.cpp --va 0x00557E40 --bin pc --match 'sub_00557E40'

extern "C" float DAT_007CE16C;
extern "C" int __cdecl sub_00443A00(int);

class Class_00557E40
{
public:
    void sub_00557E40();
    char m_pad00[0x2C];
    int m_Field2C;
    char m_pad30[0xC];
    int m_Field3C;
    float m_Field40;
    int m_Field44;
};

void Class_00557E40::sub_00557E40()
{
    int* edi = (int*)sub_00443A00(m_Field2C);
    int t;
    if (sub_00443A00(m_Field44))
        t = ((int*)sub_00443A00(m_Field44))[4];
    else
        t = 0;
    edi[9] = t;
    float v = DAT_007CE16C * m_Field40;
    *(float*)((char*)edi + 0x5C) = v + v;
    edi[10] = m_Field3C;
}

// ============================================================================
// [VERIFIED] HelicopterAITask::vfunc_31 (0x00557E90, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00557E90.cpp --va 0x00557E90 --bin pc --match 'vfunc_31@HelicopterAITask@@|vfunc_31@HelicopterAITask@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00557E90
// unit: same source as xb 0x001498B0 (HelicopterAITask::vfunc_31): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// HelicopterAITask::vfunc_31 (0x001498B0, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00443A00(int);

class HelicopterAITask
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
    virtual int vfunc_31();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
    char m_pad30[0x24];
    int m_Field54; // +0x54
    char m_pad58[0x5];
    bool m_Field5D; // +0x5D
};

int HelicopterAITask::vfunc_31()
{
    int r_eax;

    r_eax = 5;
    if (m_Field54 != 5) {
        m_Field54 = 5;
        r_eax = m_Field2C;
        r_eax = sub_00443A00(r_eax);
        if (r_eax) {
            *(int*)(r_eax + 48) = 1;
        }
        m_Field5D = false;
    }
    return r_eax;
}

// ============================================================================
// [VERIFIED] HelicopterAITask::vfunc_33 (0x00558110, 175 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably updates a state machine from an object's value, switching handlers and clearing a pending flag by state.
// ============================================================================
// bin: pc
// va: 0x00558110
// what: Probably updates a state machine from an object's value, switching handlers and clearing a pending flag by state.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int __cdecl sub_00443A00(int);
extern "C" float DAT_00763FFC;

struct Unk_00558110_2 {
    char pad_00[0x284]; /* off 0x0 */
    float unk284;       /* off 0x284 */
};

struct Unk_00558110 {
    char pad_00[0x40]; /* off 0x0 */
    int unk40;         /* off 0x40 */
    Unk_00558110_2 *sub_00636650();
};

class Class_00558110 {
  public:
    void sub_00558110(int arg0);
    void sub_00557EC0(int);
    void sub_005580C0(int);
    char m_pad00[0x28]; /* off 0x0 */
    int m_Field28;      /* off 0x28 */
    int m_Field2C;      /* off 0x2C */
    char m_pad30[0x24]; /* off 0x30 */
    int m_Field54;      /* off 0x54 */
    int m_Field58;      /* off 0x58 */
    bool m_Field5C;     /* off 0x5C */
    bool m_Field5D;     /* off 0x5D */
};

void Class_00558110::sub_00558110(int arg0) {
    int ptr = sub_00443A00(m_Field2C);
    if (ptr == 0) {
        return;
    }
    Unk_00558110 *obj = (Unk_00558110 *)ptr;
    if (obj->unk40 == 0) {
        return;
    }
    float value = ((Unk_00558110 *)sub_00443A00(m_Field28))->sub_00636650()->unk284;
    if (m_Field5D) {
        sub_00557EC0(1);
        if (value < DAT_00763FFC) {
            m_Field5D = false;
        }
    } else if (m_Field58 != m_Field54) {
        sub_00557EC0(m_Field58);
    }
    switch (m_Field54) {
    case 2:
        sub_005580C0(arg0);
        return;
    case 3:
        return;
    case 4:
        if (m_Field5C) {
            sub_00443A00(m_Field2C);
        }
        return;
    }
}

