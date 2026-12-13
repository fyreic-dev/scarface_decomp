// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEMeshBroadcast.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_07 (0x004380D0, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004380D0.cpp --va 0x004380D0 --bin pc --match 'vfunc_07@FEMeshBroadcast@@|vfunc_07@FEMeshBroadcast@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004380D0
// unit: same source as xb 0x00023180 (FEMeshBroadcast::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as FEMeshBroadcast::vfunc_07 (Proto 0x00021030), which was matched first;
// its addresses and names were swapped for this function's.

// FEMeshBroadcast::vfunc_07 (Proto 0x00023180, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FEMeshBroadcast
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(float a1);
    char m_pad04[0x8];
    float m_Field0C; // +0x0C
    char m_pad10[0x4];
    unsigned char m_Field14; // +0x14
};

void FEMeshBroadcast::vfunc_07(float a1)
{
    m_Field14 = (unsigned char)(m_Field14 | 1);
    m_Field0C = a1;
}

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_06 (0x004380E0, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004380E0.cpp --va 0x004380E0 --bin pc --match 'vfunc_06@FEMeshBroadcast@@|vfunc_06@FEMeshBroadcast@'
// bin: pc
// va: 0x004380E0
// unit: byte twin of xb 0x000231A0 (FEMeshBroadcast::vfunc_06): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEMeshBroadcast::vfunc_06 (0x000231A0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_00763FFC;

class FEMeshBroadcast
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual float vfunc_06();
    char m_pad04[0xC];
    float m_Field10; // +0x10
    int m_Field14; // +0x14
};

float FEMeshBroadcast::vfunc_06()
{
    if (m_Field14 & 1) {
        return m_Field10;
    }
    return DAT_00763FFC;
}

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_08 (0x00438100, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438100.cpp --va 0x00438100 --bin pc --match 'vfunc_08@FEMeshBroadcast@@|vfunc_08@FEMeshBroadcast@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00438100
// unit: same source as xb 0x000231C0 (FEMeshBroadcast::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// FEMeshBroadcast::vfunc_08 (0x000231C0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FEMeshBroadcast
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
    virtual void vfunc_08(float a1);
    char m_pad04[0xC];
    float m_Field10; // +0x10
    unsigned char m_Field14; // +0x14
};

void FEMeshBroadcast::vfunc_08(float a1)
{
    m_Field14 = (unsigned char)(m_Field14 | 1);
    m_Field10 = a1;
}

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_04 (0x00438740, 91 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes selected tagged values to the output according to two flag bits.
// ============================================================================
// bin: pc
// va: 0x00438740
// what: Writes selected tagged values to the output according to two flag bits.
// how: read
// tool: gpt-6-luna
struct Unk_00438740 {
    char pad_00[0x8];       /* off 0x0 */
    volatile int field_08;  /* off 0x8 */
    char pad_0C[0x4];       /* off 0xC */
    int field_10;           /* off 0x10 */
    unsigned char field_14; /* off 0x14 */
};

struct Unk_00438740_2 {
    char pad_00[0xC]; /* off 0x0 */
    void *field_0C;   /* off 0xC */
};

class Class_00438740 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int, int);
    virtual void vfunc_07(int, int);
    virtual void vfunc_08(int, int);
};

extern "C" void *__fastcall sub_00438740(Unk_00438740 *self, int unused, Unk_00438740_2 *arg0) {
    if (self->field_14 & 2) {
        Class_00438740 *p = (Class_00438740 *)arg0->field_0C;
        p->vfunc_06(0x4d554c41, 0);
        p = (Class_00438740 *)arg0->field_0C;
        p->vfunc_06(0x444d4345, 1);
        int value = self->field_08;
        p = (Class_00438740 *)arg0->field_0C;
        p->vfunc_08(0x444d4353, value);
    }
    if (self->field_14 & 1) {
        int value = self->field_10;
        Class_00438740 *p = (Class_00438740 *)arg0->field_0C;
        p->vfunc_07(0x45444146, value);
    }
    return arg0;
}

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_05 (0x004387A0, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004387A0.cpp --va 0x004387A0 --bin pc --match 'vfunc_05@FEMeshBroadcast@@|vfunc_05@FEMeshBroadcast@'
// bin: pc
// va: 0x004387A0
// unit: byte twin of xb 0x00023800 (FEMeshBroadcast::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEMeshBroadcast::vfunc_05 (0x00023800, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int, int);
    virtual void vfunc_07(int, int);
};

class FEMeshBroadcast
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

int FEMeshBroadcast::vfunc_05(int a1)
{
    if (m_Field14 & 2) {
        ((Object*)*(int*)(a1 + 12))->vfunc_06(0x444D4345, 0);
    }
    if (m_Field14 & 1) {
        ((Object*)*(int*)(a1 + 12))->vfunc_07(0x45444146, 0);
    }
    return a1;
}

// ============================================================================
// [VERIFIED] FEMeshBroadcast::vfunc_03 (0x0043DD40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FEMeshBroadcast::vfunc_03 (0x0043DD40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043D6E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class FEMeshBroadcast
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual FEMeshBroadcast* vfunc_03(int a1);
};

FEMeshBroadcast* FEMeshBroadcast::vfunc_03(int a1)
{
    sub_0043D6E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

