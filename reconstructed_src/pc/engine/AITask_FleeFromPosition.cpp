// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_FleeFromPosition.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_39 (0x0050F540, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_FleeFromPosition::vfunc_36 (Proto 0x000F0410), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromPosition::vfunc_39 (Proto 0x0050F540, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeFromPosition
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
};

void AITask_FleeFromPosition::vfunc_39()
{
    sub_0050EFB0(0);
}

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_37 (0x0050F550, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_FleeFromPosition::vfunc_34 (Proto 0x000F0420), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromPosition::vfunc_37 (Proto 0x0050F550, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeFromPosition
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
};

void AITask_FleeFromPosition::vfunc_37()
{
    sub_0050EFB0(1);
}

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_40 (0x0050F950, 120 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Gives fleeing top priority while the character is still inside the flee radius around the tracked position, else none.
// ============================================================================
// bin: pc
// va: 0x0050F950
// what: Gives fleeing top priority while the character is still inside the flee radius around the tracked position, else none.
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match ?vfunc_40@AITask_FleeFromPosition@@

extern "C" float DAT_0072F994;

struct Vector
{
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float x, y, z;
};

// A position that follows an object: refreshed from it on demand.
class Class_004016E0
{
public:
    const Vector* GetPosition()
    {
        if (m_Field10 || m_Field00)
            sub_004015D0();
        return &m_Field04;
    }
    void sub_004015D0();
    int m_Field00;
    Vector m_Field04;
    int m_Field10;
};

struct Class_0050F950_Ped
{
    char m_Pad00[0x64];
    Vector m_Field64;
};

class AITask_FleeFromPosition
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
    Class_0050F950_Ped* sub_0050D6B0();
    char m_Pad04[0x48];
    Class_004016E0 m_Field4C;
    char m_Pad60[4];
    float m_Field64;
};

int AITask_FleeFromPosition::vfunc_40()
{
    if (m_Field64 > DAT_0072F994) {
        Class_0050F950_Ped* ped = sub_0050D6B0();
        const Vector* from = m_Field4C.GetPosition();
        if ((ped->m_Field64 - *from).LengthSquared() < m_Field64 * m_Field64)
            return 0x7FFFFFFF;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_41 (0x0050F9D0, 159 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Builds a request using the current settings and sends it with a target and limits.
// ============================================================================
// bin: pc
// va: 0x0050F9D0
// what: Builds a request using the current settings and sends it with a target and limits.
// how: read
// tool: claude-haiku
extern "C" float DAT_00746614;

struct Unk_0050F9D0 {
    char pad_00[0xac]; /* off 0x0 */
    int unkAC; /* off 0xac */
};

struct Obj4C {
    void sub_004FB120(int a, int b, int c);
};

struct Unk_0050F9D0_3 {
    int unk00; /* off 0x0 */
    float unk04; /* off 0x4 */
    float unk08; /* off 0x8 */
    unsigned char unk0C; /* off 0xc */
};

struct Unk_0050F9D0_4 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    Unk_0050F9D0_3 unk08; /* off 0x8 */
    void sub_00570980(int a, int b, int c);
};

struct Unk_0050F9D0_5 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    char pad_08[0x0d]; /* off 0x8 */
    unsigned char unk15; /* off 0x15 */
    char pad_16[0x16]; /* off 0x16 */
    void sub_004FA510();
};

union Unk_0050F9D0_6 {
    float unk00; /* off 0x0 */
    int field_00; /* off 0x0 */
};

struct Obj0050F9D0 {
    char m_pad00[0x4c];
    char m_4c;
    char m_pad4d[0x13];
    int m_60;
    float m_64;
    Obj4C* sub_0050D6C0();
    char* sub_0050D6B0();
    void sub_0050F9D0();
};

void Obj0050F9D0::sub_0050F9D0() {
    Obj4C* a = sub_0050D6C0();
    Unk_0050F9D0* b = (Unk_0050F9D0*)sub_0050D6B0();
    Unk_0050F9D0_5 s2;
    s2.sub_004FA510();
    Unk_0050F9D0_4 s1;
    s1.sub_00570980(1, 0, m_60);
    s2.unk00 = s1.unk00;
    s2.unk04 = s1.unk04;
    if (b->unkAC == 6)
        s2.unk15 = 1;
    float value2 = (m_64 < DAT_00746614) ? m_64 : DAT_00746614;
    s1.unk08.unk04 = value2;
    Unk_0050F9D0_6 value;
    value.unk00 = m_64;
    s1.unk08.unk00 = value.field_00;
    s1.unk08.unk08 = 100.0f;
    s1.unk08.unk0C = 0;
    a->sub_004FB120((int)&m_4c, (int)&s2, (int)&s1.unk08);
}

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_00 (0x0050FDC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromPosition::vfunc_00 (0x0050FDC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824584[];

class AITask_FleeFromPosition
{
public:
    virtual void* vfunc_00();
};

void* AITask_FleeFromPosition::vfunc_00()
{
    return DAT_00824584;
}

// ============================================================================
// [VERIFIED] AITask_FleeFromPosition::vfunc_01 (0x005100B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromPosition::vfunc_01 (0x005100B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0050FDD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_FleeFromPosition
{
public:
    virtual void vfunc_00();
    virtual AITask_FleeFromPosition* vfunc_01(int a1);
};

AITask_FleeFromPosition* AITask_FleeFromPosition::vfunc_01(int a1)
{
    sub_0050FDD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

