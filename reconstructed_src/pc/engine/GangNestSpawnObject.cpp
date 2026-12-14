// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GangNestSpawnObject.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_00 (0x005F8EB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GangNestSpawnObject::vfunc_00 (0x005F8EB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BC84[];

class GangNestSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* GangNestSpawnObject::vfunc_00()
{
    return DAT_0082BC84;
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_04 (0x005F8ED0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// GangNestSpawnObject::vfunc_04 (0x005F8ED0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FC7A0(void);

class GangNestSpawnObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void GangNestSpawnObject::vfunc_04()
{
    sub_005FC7A0();
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_35 (0x005F8EE0, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F8EE0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F8EE0.cpp --va 0x005F8EE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@GangNestSpawnObject@@|vfunc_35@GangNestSpawnObject@' --size 24

// Same machine code as GangNestSpawnObject::vfunc_35 (0x001DFC50), which was matched first;
// its addresses and names were swapped for this function's.
// GangNestSpawnObject::vfunc_35 (0x005F8EE0, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_005FC7E0(void);

class GangNestSpawnObject {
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
    virtual int vfunc_35();
    char m_pad04[0x5C];
    int m_Field60; // +0x60
};

int GangNestSpawnObject::vfunc_35() {
    if (!(m_Field60 & 4) && sub_005FC7E0()) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_01 (0x005F8F50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GangNestSpawnObject::vfunc_01 (0x005F8F50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F8EC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GangNestSpawnObject
{
public:
    virtual void vfunc_00();
    virtual GangNestSpawnObject* vfunc_01(int a1);
};

GangNestSpawnObject* GangNestSpawnObject::vfunc_01(int a1)
{
    sub_005F8EC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_32 (0x005F8F70, 80 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005F8F70
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005F8F70.cpp --va 0x005F8F70 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@GangNestSpawnObject@@|vfunc_32@GangNestSpawnObject@' --size 80

// unit: same source as xb 0x001DFCF0 (GangNestSpawnObject::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GangNestSpawnObject::vfunc_32 (0x001DFCF0, 85 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0075BFBC[];
extern "C" void __cdecl sub_00491BF0(int, int, int, int);
extern "C" int __cdecl sub_004C0610(int);
extern "C" int __cdecl sub_004C0CE0(int);

class GangNestSpawnObject {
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
    virtual void vfunc_32(int a1, int a2, int a3);
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x40];
    int m_Field54; // +0x54
    char m_pad58[0x8];
    unsigned char m_Field60; // +0x60
};

void GangNestSpawnObject::vfunc_32(int arg0, int arg1, int arg2) {
    unsigned char flags;
    int value;
    int value2;

    flags = m_Field60;
    if (m_Field60 & 1) {
        if (m_Field54 >= 0 && (flags & 32)) {
            if (!(flags & 16)) {
                value = m_Field10;
                value2 = sub_004C0610(0);
                sub_00491BF0(3, (int)DAT_0075BFBC, sub_004C0CE0(value), value2);
                m_Field60 = (unsigned char)(m_Field60 | 16);
            }
            m_Field54 = -1;
        }
    }
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_33 (0x005F8FC0, 127 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Ticks down timers each update and plays a one-time sound effect when a countdown finishes and a flag is set.
// ============================================================================
// bin: pc
// va: 0x005F8FC0
// what: Ticks down timers each update and plays a one-time sound effect when a countdown finishes and a flag is set.
// tool: claude-haiku
extern "C" char DAT_0075BFBC[];
extern "C" int __cdecl sub_004C0610(int a);
extern "C" int __cdecl sub_004C0CE0(int a);
extern "C" int __cdecl sub_00491BF0(int a, int b, int c, int d);

struct C {
    bool sub_005FA3D0();
};

class Class_005F8FC0
{
public:
    void sub_005F8FC0(int a1, int a2, int a3);
    char m_pad00[0x10];
    int m_10;
    char m_pad14[0x54 - 0x14];
    int m_54;
    int m_58;
    int m_5c;
    unsigned char m_60;
};

void Class_005F8FC0::sub_005F8FC0(int a1, int a2, int a3)
{
    int m1 = -1;
    if (((C*)a1)->sub_005FA3D0()) {
        m_5c += m1;
        if (m_5c == 0) {
            m_5c = m1;
        }
    }
    if (m_60 & 1) {
        if (m_54 >= 0) {
            if (!((C*)a1)->sub_005FA3D0()) {
                m_54 += m1;
            }
            if (m_54 > 0) return;
            if (m_5c > 0) return;
            if (!(m_60 & 0x10)) {
                int v = m_10;
                sub_00491BF0(3, (int)DAT_0075BFBC, sub_004C0CE0(v), sub_004C0610(1));
                m_60 |= 0x10;
            }
            m_54 = m1;
        }
    }
}

// ============================================================================
// [VERIFIED] GangNestSpawnObject::vfunc_29 (0x005FC7C0, 29 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GangNestSpawnObject::vfunc_27 (Proto 0x001AA050), which was matched first;
// its addresses and names were swapped for this function's.
// GangNestSpawnObject::vfunc_29 (Proto 0x005FC7C0, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005F9F20(int);
};

class GangNestSpawnObject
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
    virtual void vfunc_29(int a1);
    void sub_00441AB0(int);
};

void GangNestSpawnObject::vfunc_29(int a1)
{
    ((Object*)a1)->sub_005F9F20((int)this);
    sub_00441AB0(a1);
}

