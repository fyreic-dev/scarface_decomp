// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WorldAmbienceSpawnObject.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 13 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_00 (0x006053F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WorldAmbienceSpawnObject::vfunc_00 (0x006053F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BCDC[];

class WorldAmbienceSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* WorldAmbienceSpawnObject::vfunc_00()
{
    return DAT_0082BCDC;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_46 (0x00605400, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WorldAmbienceSpawnObject::vfunc_46 (0x001EAFE0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00605400
// what: Reads flag bit 4 of the byte at +0xB3.
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example)
class Class_00605400
{
public:
    bool sub_00605400();
    char m_pad00[0xB3];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
    unsigned char m_Flag3 : 1;
    unsigned char m_Flag4 : 1;
};

bool Class_00605400::sub_00605400()
{
    return m_Flag4;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_47 (0x00605410, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00605410.cpp --va 0x00605410 --bin pc --match 'vfunc_47@WorldAmbienceSpawnObject@@|vfunc_47@WorldAmbienceSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00605410
// unit: same source as xb 0x001EAFF0 (WorldAmbienceSpawnObject::vfunc_47): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// WorldAmbienceSpawnObject::vfunc_47 (0x001EAFF0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class WorldAmbienceSpawnObject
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual int vfunc_47();
    char m_pad04[0xAF];
    unsigned char m_FieldB3; // +0xB3
};

int WorldAmbienceSpawnObject::vfunc_47()
{
    return (m_FieldB3 >> 5) - 1;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_04 (0x00605420, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00605420
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00605420.cpp --va 0x00605420 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@WorldAmbienceSpawnObject@@|vfunc_04@WorldAmbienceSpawnObject@' --size 52

// unit: same source as xb 0x001EB000 (WorldAmbienceSpawnObject::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// WorldAmbienceSpawnObject::vfunc_04 (0x001EB000, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006027F0(int, int);
};

extern "C" int DAT_0082C020;
extern "C" void __stdcall sub_006043A0(int);

class WorldAmbienceSpawnObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0x80];
    int m_Field84; // +0x84
    char m_pad88[0xC];
    int m_Field94; // +0x94
    int m_Field98; // +0x98
};

void WorldAmbienceSpawnObject::vfunc_04(int a1) {
    int value;

    value = a1;
    sub_006043A0(a1);
    value = m_Field98;
    if (!value) {
        value = ((Object *)DAT_0082C020)->sub_006027F0(m_Field84, 0);
        m_Field94 = value;
    }
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_41 (0x00605460, 14 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WorldAmbienceSpawnObject::vfunc_39 (Proto 0x001B1580), which was matched first;
// its addresses and names were swapped for this function's.
// WorldAmbienceSpawnObject::vfunc_41 (Proto 0x00605460, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0065AE30(int);
};

class WorldAmbienceSpawnObject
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
    virtual void vfunc_40();
    virtual void vfunc_41(int a1, int a2);
};

void WorldAmbienceSpawnObject::vfunc_41(int a1, int a2)
{
    ((Object*)a1)->sub_0065AE30(0);
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_42 (0x00605470, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00605470
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00605470.cpp --va 0x00605470 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_42@WorldAmbienceSpawnObject@@|vfunc_42@WorldAmbienceSpawnObject@' --size 28

// unit: same source as xb 0x001EB050 (WorldAmbienceSpawnObject::vfunc_42): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// WorldAmbienceSpawnObject::vfunc_42 (0x001EB050, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00605470 {
    char pad_00[0x16]; /* off 0x0 */
    char unk16[4];     /* off 0x16 */
};

class WorldAmbienceSpawnObject {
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual int vfunc_42();
    char m_pad04[0x90];
    int m_Field94; // +0x94
    char m_pad98[0x1B];
    bool m_FieldB3; // +0xB3
};

int WorldAmbienceSpawnObject::vfunc_42() {
    Unk_00605470 *obj;

    if (1 & m_FieldB3) {
        obj = (Unk_00605470 *)m_Field94;
        if (obj->unk16[0] & 127) {
            return 1;
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_45 (0x00605490, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns 8 if the object's flag bit 0 is set, otherwise 4.
// ============================================================================
// bin: pc
// va: 0x00605490
// what: Returns 8 if the object's flag bit 0 is set, otherwise 4.
// tool: claude-haiku
class Class_00605490
{
public:
    int sub_00605490();
    char m_pad00[0xB4];
    unsigned char m_FieldB4;
};

int Class_00605490::sub_00605490()
{
    return (m_FieldB4 & 1) ? 8 : 4;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_13 (0x00605570, 105 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00605570
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00605570.cpp --va 0x00605570 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@WorldAmbienceSpawnObject@@|vfunc_13@WorldAmbienceSpawnObject@' --size 105

// unit: same source as xb 0x001EB090 (WorldAmbienceSpawnObject::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// WorldAmbienceSpawnObject::vfunc_13 (0x001EB090, 110 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007DB4C0[];
extern "C" char DAT_007DB4E4[];
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class WorldAmbienceSpawnObject {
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
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
    char m_pad1F[0x79];
    int m_Field98; // +0x98
    int m_Field9C; // +0x9C
};

void WorldAmbienceSpawnObject::vfunc_13() {
    int value, value2;

    value = m_Field98;
    m_Field1E = (unsigned char)(m_Field1E | 2);
    if (m_Field98) {
        m_Field98 = sub_007027CC(sub_004447B0(value), 0, (int)DAT_007B8C70, (int)DAT_007DB4C0, 0);
    }
    value2 = m_Field9C;
    if (m_Field9C) {
        m_Field9C = sub_007027CC(sub_004447B0(value2), 0, (int)DAT_007B8C70, (int)DAT_007DB4E4, 0);
    }
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_39 (0x006055E0, 125 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Selects a distance limit from a setting and optional position checks.
// ============================================================================
// bin: pc
// va: 0x006055E0
// what: Selects a distance limit from a setting and optional position checks.
// how: read
// tool: claude-haiku
extern "C" float DAT_0072F994;
extern "C" float DAT_00746614;
extern "C" float DAT_0073ECB4;
extern "C" float DAT_0074612C;
extern "C" int DAT_00825A78;

class Obj_006055E0
{
public:
    bool sub_00604900(int a);
};

class Class_006055E0
{
public:
    float sub_006055E0(int a1, int a2);
    char m_pad00[0x9C];
    int m_Field9C;
    char m_padA0[0x8];
    volatile float m_FieldA8;
};

float Class_006055E0::sub_006055E0(int a1, int a2)
{
    float v;
    if (m_FieldA8 > DAT_0072F994) {
        v = m_FieldA8 + DAT_00746614;
    } else {
        v = DAT_0073ECB4;
    }
    if (m_Field9C != 0) {
        if (((Obj_006055E0*)m_Field9C)->sub_00604900(DAT_00825A78 + 0x64)) {
            return DAT_0073ECB4;
        }
        if (!((Obj_006055E0*)m_Field9C)->sub_00604900(a1 + 0x64)) {
            return DAT_0074612C;
        }
        return DAT_0072F994;
    }
    return v;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_40 (0x00605660, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a flag, then sets a second flag when a zero argument matches a condition byte or a related flag is already set.
// ============================================================================
// bin: pc
// va: 0x00605660
// what: Clears a flag, then sets a second flag when a zero argument matches a condition byte or a related flag is already set.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00605660.cpp --va 0x00605660 --bin pc --match 'sub_00605660'
// bin: pc
// va: 0x00605660
// unit: byte twin of xb 0x001EB0B0 (sub_001EB0B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00605660 (0x001EB0B0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00605660 {
    char pad_00[0x269];   /* off 0x0 */
    unsigned char unk269; /* off 0x269 */
};

class Class_00605660 {
  public:
    void sub_00605660(int a1, int a2);
    char m_pad00[0x77];
    unsigned char m_Field77; // +0x77
    char m_pad78[0x3B];
    unsigned char m_FieldB3; // +0xB3
    unsigned char m_FieldB4; // +0xB4
};

void Class_00605660::sub_00605660(int a1, int a2) {
    m_FieldB3 &= 253;
    if ((!a2 && (((Unk_00605660 *)a1)->unk269 & 1)) || (m_FieldB4 & 8)) {
        m_Field77 |= 16;
    }
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_37 (0x00605AF0, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00605AF0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00605AF0.cpp --va 0x00605AF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@WorldAmbienceSpawnObject@@|vfunc_37@WorldAmbienceSpawnObject@' --size 52

// unit: same source as xb 0x001EB680 (WorldAmbienceSpawnObject::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Field94
{
    int sub_005F76A0(int);
};

class Unk_00605AF0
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
    virtual int vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual int vfunc_45();
};

class WorldAmbienceSpawnObject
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
    virtual int vfunc_37();
    char m_pad04[0x90];
    Field94* m_Field94; // +0x94
    int m_Field98; // +0x98
    char m_pad9C[0x17];
    unsigned char m_FieldB3; // +0xB3
};

int WorldAmbienceSpawnObject::vfunc_37()
{
    int result;

    result = ((Unk_00605AF0*)this)->vfunc_45();
    if (m_Field98) {
        result |= 1;
    }
    if (m_FieldB3 & 1) {
        result = m_Field94->sub_005F76A0(result);
        m_FieldB3 &= ~1;
    }
    return result;
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_38 (0x00605B30, 489 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates timed activation and creates a configured actor when enabled, eligible, within the zone or radius, and the location is unoccupied.
// ============================================================================
// bin: pc
// va: 0x00605B30
// what: Updates timed activation and creates a configured actor when enabled, eligible, within the zone or radius, and the location is unoccupied.
// tool: antigravity:gemini-4-neon-high
// how: read

struct Vector {
    float x, y, z;
    const Vector sub_004012A0(const Vector& v) const;
    float sub_00401880() const;
};

struct TimeMgr {
    int sub_005EC8A0();
};

struct Zone {
    bool sub_00604900(const Vector* pos);
};

struct Player {
    char pad00[0x64];
    Vector m_pos;
};

struct Actor {
    bool sub_00573300(bool a1);
};

struct SpawnMgr {
    bool sub_004EBC50(const Vector* pos, float radius, bool flag);
    Actor* sub_004ED390(void* a1, void* a2, const Vector* a3, void* a4, unsigned char a5, int a6, int a7, int a8);
};

extern "C" {
    TimeMgr* __cdecl sub_005EC7B0();
    extern Player* DAT_00825A78;
    extern SpawnMgr* DAT_00822AF8;
    void __cdecl sub_00604580(Actor* o, int p, unsigned char b3, unsigned char b4, unsigned char b5, float t);
}

class Class_00605B30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual void v37(); // +0x94
    virtual void sub_00605B30(const Vector* arg); // +0x98
    virtual void v39(); virtual void v40(); virtual void v41();
    virtual bool v42(); // +0xa8
    virtual void v43();
    virtual bool v44(); // +0xb0

    char pad04[0x50];
    char m_54[0x10];
    Vector m_64;
    char pad70[7];
    unsigned char m_77_0 : 1;
    char m_78[0x24];
    Zone* m_9c;
    float m_a0;
    int m_a4;
    float m_a8;
    float m_ac;
    unsigned char m_b0;
    unsigned char m_b1;
    unsigned char m_b2;
    unsigned char m_b3_0 : 1;
    unsigned char m_b3_1 : 1;
    unsigned char m_b3_2 : 1;
    unsigned char m_b3_3 : 1;
    unsigned char : 0;
    unsigned char m_b4_0 : 1;
    unsigned char m_b4_1 : 1;
    unsigned char m_b4_2 : 1;
    unsigned char : 0;
    char padb5[3];
    int m_b8;

    void sub_006059C0(const Vector* a, bool b);
};

void Class_00605B30::sub_00605B30(const Vector* arg) {
    if (m_b1 != m_b0) {
        int time = sub_005EC7B0()->sub_005EC8A0();
        if (time >= 0) {
            int start = m_b0 * 10;
            int end = m_b1 * 10;
            m_a0 = 0.0f;
            if ((start < end) ? (start <= time && time <= end) : (start <= time || time <= end)) {
                m_a0 = (float)m_b2 * 0.1f;
            }
        }
    }

    if (m_77_0 && !(m_a0 <= 0.0f)) {
        sub_006059C0(arg, false);
        if (m_b3_0 && !v42() && v44() && !m_b3_1) {
            bool inZone;
            if (m_9c) {
                inZone = m_9c->sub_00604900(&DAT_00825A78->m_pos);
            } else {
                float r = m_a8;
                inZone = arg->sub_004012A0(m_64).sub_00401880() < r * r;
            }
            if (inZone) {
                if (!DAT_00822AF8->sub_004EBC50(&m_64, 0.1f, false)) {
                    Actor* actor = DAT_00822AF8->sub_004ED390(this, m_78, &m_64, m_54, m_b4_2, 0, 0, 0);
                    if (actor) {
                        m_b3_1 = 1;
                        sub_00604580(actor, m_b8, m_b3_2, m_b3_3, m_b4_1, m_ac);
                        actor->sub_00573300(false);
                    }
                }
            }
        }
    } else {
        v37();
    }
}

// ============================================================================
// [VERIFIED] WorldAmbienceSpawnObject::vfunc_01 (0x00605DA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WorldAmbienceSpawnObject::vfunc_01 (0x00605DA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00605D20(void);
extern "C" void __cdecl sub_0043CE70(int);

class WorldAmbienceSpawnObject
{
public:
    virtual void vfunc_00();
    virtual WorldAmbienceSpawnObject* vfunc_01(int a1);
};

WorldAmbienceSpawnObject* WorldAmbienceSpawnObject::vfunc_01(int a1)
{
    sub_00605D20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

