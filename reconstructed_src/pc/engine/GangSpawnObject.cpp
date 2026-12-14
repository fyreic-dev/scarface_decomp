// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GangSpawnObject.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_00 (0x005F9340, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_00 (0x005F9340, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BF18[];

class GangSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* GangSpawnObject::vfunc_00()
{
    return DAT_0082BF18;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_37 (0x005F9350, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F9350.cpp --va 0x005F9350 --bin pc --match 'vfunc_37@GangSpawnObject@@|vfunc_37@GangSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005F9350
// unit: same source as xb 0x001E0130 (GangSpawnObject::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GangSpawnObject::vfunc_37 (0x001E0130, 79 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field8C
{
    void sub_005F76A0(int);
};

struct Object
{
    void sub_005F76A0(int);
};

class GangSpawnObject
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
    char m_pad04[0x74];
    int m_Field78; // +0x78
    char m_pad7C[0x10];
    Field8C* m_Field8C; // +0x8C
    bool m_Field90; // +0x90
};

void GangSpawnObject::vfunc_37()
{
    int r_ebp, r_edi, r_esi;

    r_esi = (int)(((char*)this + 0x81));
    r_edi = (int)(&m_Field78);
    r_ebp = 2;
    do {
        if (*(unsigned char*)r_esi) {
            ((Object*)*(int*)r_edi)->sub_005F76A0(16);
            *(bool*)r_esi = false;
        }
        r_edi += 4;
        r_esi += 1;
        r_ebp -= 1;
    } while (r_ebp);
    if (m_Field90) {
        m_Field8C->sub_005F76A0(16);
        m_Field90 = false;
    }
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_40 (0x005F93B0, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Decrements one of two counters based on the argument, and when the main counter reaches zero, resets a flag and sets a state to 3.
// ============================================================================
// bin: pc
// va: 0x005F93B0
// what: Decrements one of two counters based on the argument, and when the main counter reaches zero, resets a flag and sets a state to 3.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_005F93B0.cpp --va 0x005F93B0 --bin pc --match 'sub_005F93B0'
// bin: pc
// va: 0x005F93B0
// unit: byte twin of xb 0x001E0400 (sub_001E0400): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_005F93B0 (0x001E0400, 67 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_005F93B0
{
public:
    int sub_005F93B0(int a1, int a2);
    char m_pad00[0x9C];
    int m_Field9C; // +0x9C
    int m_FieldA0; // +0xA0
    char m_padA4[0x4];
    bool m_FieldA8; // +0xA8
    char m_padA9[0x3];
    int m_FieldAC; // +0xAC
};

int Class_005F93B0::sub_005F93B0(int a1, int a2)
{
    int r_eax;

    r_eax = a2;
    if (!a2) {
        m_Field9C += -1;
    } else {
        if (a2 != 1) goto L_1D;
        m_FieldA0 += -1;
    }
L_1D:
    if (!m_Field9C) {
        if (!m_FieldA8) goto L_40;
        m_FieldA8 = false;
        m_FieldAC = 3;
    }
L_40:
    return r_eax;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_41 (0x005F9400, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F9400.cpp --va 0x005F9400 --bin pc --match 'vfunc_41@GangSpawnObject@@|vfunc_41@GangSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005F9400
// unit: same source as xb 0x001E01D0 (GangSpawnObject::vfunc_41): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GangSpawnObject::vfunc_41 (0x001E01D0, 82 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0065AE30(int);
};

class GangSpawnObject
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
    char m_pad04[0x98];
    int m_Field9C; // +0x9C
    int m_FieldA0; // +0xA0
    char m_padA4[0x4];
    bool m_FieldA8; // +0xA8
    char m_padA9[0x3];
    int m_FieldAC; // +0xAC
};

void GangSpawnObject::vfunc_41(int a1, int a2)
{
    int r_eax;

    r_eax = a2;
    if (!a2) {
        m_Field9C -= 1;
    } else {
        if (r_eax != 1) goto L_29;
        m_FieldA0 -= 1;
    }
    ((Object*)a1)->sub_0065AE30(0);
L_29:
    r_eax = m_Field9C;
    if (!r_eax) {
        r_eax = m_FieldA8;
        if (!((unsigned char)r_eax)) goto L_4E;
        m_FieldA8 = false;
        m_FieldAC = 3;
    }
L_4E:
    ;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_42 (0x005F9460, 100 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when any of the gang spawner's three enabled entries points to an object whose status bits are set.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005F9460.cpp --va 0x005F9460 --bin pc --match 'vfunc_42@GangSpawnObject@@|vfunc_42@GangSpawnObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005F9460
// what: Returns true when any of the gang spawner's three enabled entries points to an object whose status bits are set.
// how: twin
// unit: same source as xb 0x001E0230 (GangSpawnObject::vfunc_42): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

extern "C" bool __fastcall sub_005F9460(char* value, int unused)
{
    int index2;
    int cursor2;
    bool result = false;
    int index = 0;
    int cursor = (int)value + 120;
    do {
        if (*(unsigned char*)((char*)(int)value + index + 129) != 0) {
            result = (*(unsigned char*)((char*)*(int*)cursor + 0x16) & 127) != 0;
            if (result != 0) {
                return result;
            }
        }
        ++index;
        cursor += 4;
    } while (index < 2);
    if (result == 0) {
        index2 = 0;
        cursor2 = (int)value + 140;
        do {
            if (*(unsigned char*)((char*)(int)value + index2 + 144) != 0) {
                result = (*(unsigned char*)((char*)*(int*)cursor2 + 0x16) & 127) != 0;
                if (result != 0) {
                    return result;
                }
            }
            ++index2;
            cursor2 += 4;
        } while (index2 < 1);
    }
    return result;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_39 (0x005F9860, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Selects one of two scalar constants according to whether the selected object's state is at least four.
// ============================================================================
// bin: pc
// va: 0x005F9860
// what: Selects one of two scalar constants according to whether the selected object's state is at least four.
// tool: claude-haiku
// how: read

extern "C" float DAT_00746128;
extern "C" float DAT_0072FA40;

struct Obj_005F9860;

struct Inner_005F9860
{
    Obj_005F9860* sub_00637370();
};

struct Obj_005F9860
{
    char m_pad00[0xAC];
    int m_FieldAC;
    Inner_005F9860* sub_00636650(int a);
};

extern "C" float __stdcall sub_005F9860(Obj_005F9860* a1, int a2)
{
    if (a2 == 0) {
        if (a1->m_FieldAC >= 4) {
            return DAT_00746128;
        }
    } else if (a2 == 1) {
        Obj_005F9860* o = a1->sub_00636650(0)->sub_00637370();
        if (o && o->m_FieldAC >= 4) {
            return DAT_00746128;
        }
    }
    return DAT_0072FA40;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_01 (0x005F98B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_01 (0x005F98B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F94D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GangSpawnObject
{
public:
    virtual void vfunc_00();
    virtual GangSpawnObject* vfunc_01(int a1);
};

GangSpawnObject* GangSpawnObject::vfunc_01(int a1)
{
    sub_005F94D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GangSpawnObject::vfunc_45 (0x006E4150, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: GangSpawnObject: Always returns 16.
// ============================================================================
// Same machine code as GangSpawnObject::vfunc_43 (Proto 0x00213E60), which was matched first;
// its addresses and names were swapped for this function's.
// GangSpawnObject::vfunc_45 (Proto 0x006E4150, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GangSpawnObject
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
    virtual int vfunc_45();
};

int GangSpawnObject::vfunc_45()
{
    return 16;
}

