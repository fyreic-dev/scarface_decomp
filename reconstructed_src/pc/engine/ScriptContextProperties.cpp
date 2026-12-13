// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ScriptContextProperties.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ScriptContextProperties::vfunc_04 (0x00499320, 204 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00499320
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ScriptContextProperties::vfunc_04 (PC 0x00499320, 204 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 2 object(s) with destructors (reports/eh_frames_pc.json).

extern "C" char DAT_0073AB14[];
extern "C" char DAT_0073AB30[];
void __stdcall sub_004444D0(int);
int __cdecl sub_005D87E0(int);
int __cdecl sub_006DC230(int, int);

class ScriptContextProperties
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x10];
    int m_Field20; // +0x20
    char m_pad24[0x8];
    float m_Field2C; // +0x2C
    float m_Field30; // +0x30
    char m_pad34[0xC];
    int m_Field40; // +0x40
    unsigned char m_Field44; // +0x44
    char m_pad45[0x4];
    bool m_Field49; // +0x49
};

int ScriptContextProperties::vfunc_04(int a1)
{
    int r_eax;

    r_eax = a1;
    sub_004444D0(a1);
    m_Field30 = m_Field2C * m_Field2C;
    r_eax = sub_005D87E0(m_Field20);
    m_Field44 = (unsigned char)r_eax;
    static int s_0081C6E4 = sub_006DC230((int)DAT_0073AB30, 0);
    r_eax = 2;
    static int s_0081C6E0 = sub_006DC230((int)DAT_0073AB14, 0);
    r_eax = m_Field0C;
    if (r_eax == s_0081C6E4) {
        m_Field40 = 1;
    }
    if (r_eax == s_0081C6E0) {
        m_Field49 = true;
    }
    return r_eax;
}

// ============================================================================
// [VERIFIED] ScriptContextProperties::vfunc_29 (0x00499440, 59 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably passes two mapped field values from the arguments to a helper together with a fixed table pointer.
// ============================================================================
// bin: pc
// va: 0x00499440
// what: Probably passes two mapped field values from the arguments to a helper together with a fixed table pointer.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00499440.cpp --va 0x00499440 --bin pc --match 'sub_00499440'
// unit: byte twin of xb 0x000770D0 (sub_000770D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00499440 (0x000770D0, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0073AB48[];
extern "C" void __cdecl sub_00492520(int, int, int, int, int);
extern "C" int __cdecl sub_004C0CE0(int);

struct Unk_00499440 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

struct Unk_00499440_2 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

class Class_00499440 {
  public:
    void sub_00499440(int a1, int a2);
};

void Class_00499440::sub_00499440(int a1, int a2) {
    int value_a2, value_a1;

    value_a2 = ((Unk_00499440 *)a2)->unk10;
    value_a1 = ((Unk_00499440_2 *)a1)->unk10;
    sub_00492520((int)this, 3, (int)DAT_0073AB48, sub_004C0CE0(value_a1), sub_004C0CE0(value_a2));
}

// ============================================================================
// [VERIFIED] ScriptContextProperties::vfunc_30 (0x004994B0, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads a value from each of two records, converts them, and passes them to the shared handler with a fixed tag.
// ============================================================================
// bin: pc
// va: 0x004994B0
// what: Reads a value from each of two records, converts them, and passes them to the shared handler with a fixed tag.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_004994B0.cpp --va 0x004994B0 --bin pc --match 'sub_004994B0'
// unit: byte twin of xb 0x00077470 (sub_00077470): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" char DAT_0073AB50[];
extern "C" void __cdecl sub_00492520(int, int, int, int, int);
extern "C" int __cdecl sub_004C0CE0(int);

struct Unk_004994B0 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

class Class_004994B0 {
  public:
    void sub_004994B0(int arg0, int arg1);
};

void Class_004994B0::sub_004994B0(int arg0, int arg1) {
    Unk_004994B0 *ptr0 = (Unk_004994B0 *)arg0;
    Unk_004994B0 *ptr1 = (Unk_004994B0 *)arg1;
    int value1;
    int value0;

    if (ptr1) {
        value1 = ptr1->unk10;
    } else {
        value1 = 0;
    }
    value0 = ptr0->unk10;
    value1 = sub_004C0CE0(value1);
    sub_00492520((int)this, 3, (int)DAT_0073AB50, sub_004C0CE0(value0), value1);
}

// ============================================================================
// [VERIFIED] ScriptContextProperties::vfunc_00 (0x004995A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ScriptContextProperties::vfunc_00 (0x004995A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0081C6FC[];

class ScriptContextProperties
{
public:
    virtual void* vfunc_00();
};

void* ScriptContextProperties::vfunc_00()
{
    return DAT_0081C6FC;
}

// ============================================================================
// [VERIFIED] ScriptContextProperties::vfunc_01 (0x0061C9A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ScriptContextProperties::vfunc_01 (0x0061C9A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062AE50(void);
extern "C" void __cdecl sub_0043CE70(int);

class ScriptContextProperties
{
public:
    virtual void vfunc_00();
    virtual ScriptContextProperties* vfunc_01(int a1);
};

ScriptContextProperties* ScriptContextProperties::vfunc_01(int a1)
{
    sub_0062AE50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

