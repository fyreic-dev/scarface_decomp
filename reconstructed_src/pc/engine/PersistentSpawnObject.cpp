// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PersistentSpawnObject.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_00 (0x005FC8D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentSpawnObject::vfunc_00 (0x005FC8D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BE68[];

class PersistentSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* PersistentSpawnObject::vfunc_00()
{
    return DAT_0082BE68;
}

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_43 (0x005FC8E0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PersistentSpawnObject::vfunc_43 (0x001E35C0), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentSpawnObject::vfunc_43 (0x005FC8E0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class PersistentSpawnObject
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
    virtual bool vfunc_43();
    char m_pad04[0x202];
    bool m_Field206; // +0x206
};

bool PersistentSpawnObject::vfunc_43()
{
    return m_Field206;
}

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_01 (0x005FCA20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentSpawnObject::vfunc_01 (0x005FCA20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FC8F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PersistentSpawnObject
{
public:
    virtual void vfunc_00();
    virtual PersistentSpawnObject* vfunc_01(int a1);
};

PersistentSpawnObject* PersistentSpawnObject::vfunc_01(int a1)
{
    sub_005FC8F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_49 (0x005FCA40, 222 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks squared distance against configured radii and updates distance flags.
// ============================================================================
// bin: pc
// va: 0x005FCA40
// what: Checks squared distance against configured radii and updates distance flags.
// how: read
// tool: gpt-6.1-sol
extern "C" float DAT_007495E8;
extern "C" float DAT_0072F994;

class Class_005FCA40
{
public:
    void sub_005FCA40(const float* a1);
    char m_pad00[0x64];
    float m_Field64; // +0x64
    float m_Field68; // +0x68
    float m_Field6C; // +0x6C
    char m_pad70[0x7];
    unsigned char m_Field77; // +0x77
    char m_pad78[0x78];
    int m_FieldF0; // +0xF0
    int m_FieldF4; // +0xF4
    char m_padF8[0x100];
    float m_Field1F8; // +0x1F8
    float m_Field1FC; // +0x1FC
};

void Class_005FCA40::sub_005FCA40(const float* a1)
{
    float d=-1.f;
    if(m_Field1F8>=0.f){
        float dx=m_Field64-a1[0],dy=m_Field68-a1[1],dz=m_Field6C-a1[2];
        d=dz*dz+dy*dy+dx*dx;
        if(d>=m_Field1F8*m_Field1F8 &&m_FieldF4==0)m_FieldF0=0;
    }
    if(m_Field1FC>=0.f){
        if(d<0.f){
            float dx=m_Field64-a1[0],dy=m_Field68-a1[1],dz=m_Field6C-a1[2];
            d=dz*dz+dy*dy+dx*dx;
        }
        if(d>=m_Field1FC*m_Field1FC)m_Field77|=0x10;
    }
}

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_50 (0x005FCB20, 47 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FCB20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FCB20.cpp --va 0x005FCB20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_50@PersistentSpawnObject@@|vfunc_50@PersistentSpawnObject@' --size 47

// Same machine code as PersistentSpawnObject::vfunc_50 (0x001E37B0), which was matched first;
// its addresses and names were swapped for this function's.
// PersistentSpawnObject::vfunc_50 (0x005FCB20, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class PersistentSpawnObject {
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
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual bool vfunc_50(int a1, int a2, int a3, int a4, int a5);
    char m_pad04[0x50];
    int m_Field54; // +0x54
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
    char m_pad60[0x4];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
};

struct Unk_005FCB20 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

bool PersistentSpawnObject::vfunc_50(int a1, int a2, int a3, int a4, int a5) {
    Unk_005FCB20 *out2 = (Unk_005FCB20 *)a2;
    Unk_005FCB20 *out3 = (Unk_005FCB20 *)a3;
    out2->unk00 = m_Field64;
    out2->unk04 = m_Field68;
    out2->unk08 = m_Field6C;
    out3->unk00 = m_Field54;
    out3->unk04 = m_Field58;
    out3->unk08 = m_Field5C;
    return true;
}

// ============================================================================
// [VERIFIED] PersistentSpawnObject::vfunc_56 (0x005FCB50, 93 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: PersistentSpawnObject: with entries at +0x98, calls 0x1EA230 with initialActivity, the attract flags, isStaffMember and range; else slot 57 if +0xAC has any.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005FCB50.cpp --va 0x005FCB50 --bin pc --match 'vfunc_56@PersistentSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005FCB50
// what: PersistentSpawnObject: with entries at +0x98, calls 0x1EA230 with initialActivity, the attract flags, isStaffMember and range; else slot 57 if +0xAC has any.
// how: twin
// unit: same source as xb 0x001E37E0 (xb_001E37E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" void __cdecl sub_00604580(int a1, const char* activity, bool useNearest, bool moveToNearest, bool isStaff, float range);

// A list of pointers kept as begin / end.
struct PointerList
{
    int* m_Begin;
    int* m_End;
    unsigned int Size() const { return m_End - m_Begin; }
};

class PersistentSpawnObject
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
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56(int a1);
    virtual void vfunc_57(int a1);
    char m_pad04[0x94];
    PointerList m_Field98;                    // +0x98
    char m_padA0[0x0C];
    PointerList m_FieldAC;                    // +0xAC
    char m_padB4[0x140];
    const char* m_initialActivity;            // +0x1F4
    char m_pad1F8[0x08];
    float m_maximumAPRange;                   // +0x200
    bool m_useNearestAttractPoint;            // +0x204
    bool m_moveToAndUseNearestAttractPoint;   // +0x205
    bool m_Field206;                          // +0x206
    bool m_isStaffMember;                     // +0x207
};

void PersistentSpawnObject::vfunc_56(int a1)
{
    if (m_Field98.Size() > 0) {
        sub_00604580(a1, m_initialActivity, m_useNearestAttractPoint, m_moveToAndUseNearestAttractPoint, m_isStaffMember, m_maximumAPRange);
    } else if (m_FieldAC.Size() > 0) {
        vfunc_57(a1);
    }
}

