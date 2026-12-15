// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEGroupObject.cpp (20 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 20 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_00 (0x00438AB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FEGroupObject::vfunc_00 (0x00438AB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C300[];

class FEGroupObject
{
public:
    virtual void* vfunc_00();
};

void* FEGroupObject::vfunc_00()
{
    return DAT_0080C300;
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_32 (0x00438AD0, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438AD0.cpp --va 0x00438AD0 --bin pc --match 'vfunc_32@FEGroupObject@@|vfunc_32@FEGroupObject@'
// bin: pc
// va: 0x00438AD0
// unit: byte twin of xb 0x00023B30 (FEGroupObject::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_32 (0x00023B30, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field40
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
};

class FEGroupObject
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
    virtual void vfunc_32(bool a1);
    char m_pad04[0x3C];
    Field40* m_Field40; // +0x40
};

void FEGroupObject::vfunc_32(bool a1)
{
    *(bool*)((int)m_Field40 + 16) = a1;
    m_Field40->vfunc_08();
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_33 (0x00438AF0, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438AF0.cpp --va 0x00438AF0 --bin pc --match 'vfunc_33@FEGroupObject@@|vfunc_33@FEGroupObject@'
// bin: pc
// va: 0x00438AF0
// unit: byte twin of xb 0x00023B50 (FEGroupObject::vfunc_33): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_33 (0x00023B50, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field40
{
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
    virtual bool vfunc_10();
};

class FEGroupObject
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
    virtual void vfunc_33(int a1);
    char m_pad04[0x3C];
    Field40* m_Field40; // +0x40
};

void FEGroupObject::vfunc_33(int a1)
{
    *(unsigned char*)a1 = m_Field40->vfunc_10();
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_17 (0x00438B10, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438B10.cpp --va 0x00438B10 --bin pc --match 'vfunc_17@FEGroupObject@@|vfunc_17@FEGroupObject@'
// bin: pc
// va: 0x00438B10
// unit: byte twin of xb 0x00023B70 (FEGroupObject::vfunc_17): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_17 (0x00023B70, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field40
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
};

class FEGroupObject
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
    virtual void vfunc_17(bool a1);
    char m_pad04[0x3C];
    Field40* m_Field40; // +0x40
};

void FEGroupObject::vfunc_17(bool a1)
{
    *(bool*)((int)m_Field40 + 19) = a1;
    m_Field40->vfunc_08();
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_34 (0x00438B30, 15 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00438B30
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00438B30.cpp --va 0x00438B30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_34@FEGroupObject@@|vfunc_34@FEGroupObject@' --size 15

// unit: byte twin of xb 0x00023B90 (FEGroupObject::vfunc_34): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00438B30 {
    char pad_00[0x13]; /* off 0x0 */
    bool unk13;        /* off 0x13 */
};

class FEGroupObject {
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
    virtual int vfunc_34(int a1);
    char m_pad04[0x3C];
    int m_Field40; // +0x40
};

int FEGroupObject::vfunc_34(int arg0) {
    Unk_00438B30 *ptr = (Unk_00438B30 *)m_Field40;
    bool *out = (bool *)arg0;

    *out = ptr->unk13;
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_01 (0x00438C00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FEGroupObject::vfunc_01 (0x00438C00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00438AC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class FEGroupObject
{
public:
    virtual void vfunc_00();
    virtual FEGroupObject* vfunc_01(int a1);
};

FEGroupObject* FEGroupObject::vfunc_01(int a1)
{
    sub_00438AC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_29 (0x00441AB0, 128 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks whether an object can join this owner, adds it to the member collection, and transfers it from its previous owner.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00441AB0.cpp --va 0x00441AB0 --bin pc --match sub_00441AB0@Obj
// bin: pc
// what: Checks whether an object can join this owner, adds it to the member collection, and transfers it from its previous owner.
// va: 0x00441AB0
// tool: claude-opus
// how: read

extern "C" int __cdecl sub_007027CC(void*, int, int, int, int);
extern "C" int DAT_007b8c70[];
extern "C" int DAT_007bbe3c[];

struct P {
    void* sub_004439C0();
    void sub_00443F20(void* o);
};

struct Sub1 {
    int sub_00442580(int v);
};

struct Sub2 {
    bool sub_004C04D0(void* p);
};

#define V(n) virtual void v##n() = 0;
struct Vi {
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    virtual void v30(void* p) = 0;
};

struct Obj {
    char p0[0x10];
    int f10;
    char p1[0x30 - 0x14];
    Sub2 f30;
    int getF10() const { return f10; }
    bool sub_00441AB0(void* p);
};

bool Obj::sub_00441AB0(void* p) {
    if (p == 0)
        return false;
    void* b = ((P*)p)->sub_004439C0();
    if (b == (void*)this)
        return true;
    if (p == (void*)this)
        return false;
    int r = sub_007027CC(p, 0, (int)DAT_007b8c70, (int)DAT_007bbe3c, 0);
    if (r != 0) {
        if (((Sub1*)r)->sub_00442580(getF10()) != 0)
            return false;
    }
    if (!f30.sub_004C04D0(p))
        return false;
    if (b != 0)
        ((Vi*)b)->v30(p);
    ((P*)p)->sub_00443F20((void*)this);
    return true;
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_30 (0x00441B30, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00441B30
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00441B30.cpp --va 0x00441B30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@FEGroupObject@@|vfunc_30@FEGroupObject@' --size 46

// unit: byte twin of xb 0x00029060 (FEGroupObject::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_30 (0x00029060, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field30 {
    void sub_004C03E0(int);
};

struct Object {
    int sub_004439C0();
    void sub_00443F20(int);
};

class FEGroupObject {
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
    virtual void vfunc_30(int a1);
    char m_pad04[0x2C];
    Field30 m_Field30; // +0x30
};

void FEGroupObject::vfunc_30(int a1) {
    if (a1) {
        if (((Object *)a1)->sub_004439C0() == (int)this) {
            m_Field30.sub_004C03E0(a1);
            ((Object *)a1)->sub_00443F20(0);
        }
    }
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_04 (0x004422E0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004422E0.cpp --va 0x004422E0 --bin pc --match 'vfunc_04@FEGroupObject@@|vfunc_04@FEGroupObject@'
// bin: pc
// va: 0x004422E0
// unit: byte twin of xb 0x0020C440 (FEGroupObject::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: gemini-3.8-flash (the xb match), carried over by port_twins.py

// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// FEGroupObject::vfunc_04 (0x0020C440, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004444D0(void);

class FEGroupObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void FEGroupObject::vfunc_04()
{
    sub_004444D0();
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_31 (0x004424D0, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004424D0.cpp --va 0x004424D0 --bin pc --match 'vfunc_31@FEGroupObject@@|vfunc_31@FEGroupObject@'
// bin: pc
// va: 0x004424D0
// unit: byte twin of xb 0x000298E0 (FEGroupObject::vfunc_31): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_31 (0x000298E0, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FEGroupObject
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
    virtual void vfunc_30(int);
    virtual void vfunc_31();
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

void FEGroupObject::vfunc_31()
{
    if (m_Field38 > 0) {
        do {
            vfunc_30(*(int*)m_Field30);
        } while (m_Field38 > 0);
    }
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_19 (0x00442860, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00442860
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00442860.cpp --va 0x00442860 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_19@FEGroupObject@@|vfunc_19@FEGroupObject@' --size 51

// unit: same source as xb 0x00029BF0 (FEGroupObject::vfunc_19): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_19 (0x00029BF0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_19(int);
};

class FEGroupObject {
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
    virtual bool vfunc_19(int a1);
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

bool FEGroupObject::vfunc_19(int a1) {
    int count;
    int index;

    count = m_Field38;
    index = 0;
    if (count > 0) {
        do {
            ((Object *)*(int *)(m_Field30 + (((short)((unsigned short)index)) * 4)))->vfunc_19(a1);
            index += 1;
        } while (index < count);
    }
    return true;
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_10 (0x004428A0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004428A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004428A0.cpp --va 0x004428A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@FEGroupObject@@|vfunc_10@FEGroupObject@' --size 41

// unit: same source as xb 0x00029C30 (FEGroupObject::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_10 (0x00029C30, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
};

class FEGroupObject {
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
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

void FEGroupObject::vfunc_10() {
    int count, index;

    count = m_Field38;
    index = 0;
    if (count > 0) {
        do {
            ((Object *)*(int *)(m_Field30 + (((short)((unsigned short)index)) * 4)))->vfunc_10();
            index += 1;
        } while (index < count);
    }
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_11 (0x004428D0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004428D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004428D0.cpp --va 0x004428D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@FEGroupObject@@|vfunc_11@FEGroupObject@' --size 41

// unit: same source as xb 0x00029C60 (FEGroupObject::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_11 (0x00029C60, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
};

class FEGroupObject {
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
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

void FEGroupObject::vfunc_11() {
    int count, index;

    count = m_Field38;
    index = 0;
    if (count > 0) {
        do {
            ((Object *)*(int *)(m_Field30 + (((short)((unsigned short)index)) * 4)))->vfunc_11();
            index += 1;
        } while (index < count);
    }
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_12 (0x00442900, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00442900
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00442900.cpp --va 0x00442900 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_12@FEGroupObject@@|vfunc_12@FEGroupObject@' --size 49

// unit: same source as xb 0x00029C90 (FEGroupObject::vfunc_12): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_12 (0x00029C90, 47 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_12(int);
};

class FEGroupObject {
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
    virtual void vfunc_12(int a1);
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

void FEGroupObject::vfunc_12(int a1) {
    int count;
    int index;

    count = m_Field38;
    index = 0;
    if (count > 0) {
        do {
            ((Object *)*(int *)(m_Field30 + (((short)((unsigned short)index)) * 4)))->vfunc_12(a1);
            index += 1;
        } while (index < count);
    }
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_23 (0x00442B60, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FEGroupObject::vfunc_23 (0x00029ED0), which was matched first;
// its addresses and names were swapped for this function's.
// FEGroupObject::vfunc_23 (0x00442B60, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445890(int, int, int, int);

class FEGroupObject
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

void FEGroupObject::vfunc_23(int a1)
{
    sub_00445890((int)this, a1, (int)(&m_Field20), 8);
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_24 (0x00442B80, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FEGroupObject::vfunc_23 (0x00029ED0), which was matched first;
// its addresses and names were swapped for this function's.
// FEGroupObject::vfunc_24 (0x00442B80, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004458D0(int, int, int, int);

class FEGroupObject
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

void FEGroupObject::vfunc_24(int a1)
{
    sub_004458D0((int)this, a1, (int)(&m_Field20), 8);
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_25 (0x00442BA0, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00442BA0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00442BA0.cpp --va 0x00442BA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_25@FEGroupObject@@|vfunc_25@FEGroupObject@' --size 41

// unit: byte twin of xb 0x00029F10 (FEGroupObject::vfunc_25): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as FEGroupObject::vfunc_23 (Proto 0x00027760), which was matched first;
// its addresses and names were swapped for this function's.

// FEGroupObject::vfunc_25 (Proto 0x00029F10, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_004439C0(void);
extern "C" bool __cdecl sub_00445920(int, int, int);

class FEGroupObject {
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

bool FEGroupObject::vfunc_25(int a1) {
    int value;

    value = sub_004439C0();
    if (value == a1) {
        return true;
    }
    return sub_00445920(a1, (int)this + 32, 8);
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_26 (0x00442BD0, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442BD0.cpp --va 0x00442BD0 --bin pc --match 'vfunc_26@FEGroupObject@@|vfunc_26@FEGroupObject@'
// bin: pc
// va: 0x00442BD0
// unit: byte twin of xb 0x00029F40 (FEGroupObject::vfunc_26): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_26 (0x00029F40, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445720(int, int);

class FEGroupObject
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

void FEGroupObject::vfunc_26()
{
    sub_00445720((int)this, (int)(&m_Field20));
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_27 (0x00442BE0, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442BE0.cpp --va 0x00442BE0 --bin pc --match 'vfunc_27@FEGroupObject@@|vfunc_27@FEGroupObject@'
// bin: pc
// va: 0x00442BE0
// unit: byte twin of xb 0x00029F50 (FEGroupObject::vfunc_27): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_27 (0x00029F50, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00445760(int, int);

class FEGroupObject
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

void FEGroupObject::vfunc_27()
{
    sub_00445760((int)this + 32, 8);
}

// ============================================================================
// [VERIFIED] FEGroupObject::vfunc_28 (0x00442BF0, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442BF0.cpp --va 0x00442BF0 --bin pc --match 'vfunc_28@FEGroupObject@@|vfunc_28@FEGroupObject@'
// bin: pc
// va: 0x00442BF0
// unit: byte twin of xb 0x00029F60 (FEGroupObject::vfunc_28): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEGroupObject::vfunc_28 (0x00029F60, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00445790(int, int, int);

class FEGroupObject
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

int FEGroupObject::vfunc_28(int a1)
{
    return *(int*)sub_00445790(a1, (int)this + 32, 8);
}

