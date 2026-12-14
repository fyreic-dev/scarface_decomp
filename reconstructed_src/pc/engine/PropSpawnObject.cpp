// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PropSpawnObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PropSpawnObject::vfunc_00 (0x005FD910, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PropSpawnObject::vfunc_00 (0x005FD910, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BBA8[];

class PropSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* PropSpawnObject::vfunc_00()
{
    return DAT_0082BBA8;
}

// ============================================================================
// [VERIFIED] PropSpawnObject::vfunc_41 (0x005FDAE0, 98 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FDAE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FDAE0.cpp --va 0x005FDAE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_41@PropSpawnObject@@|vfunc_41@PropSpawnObject@' --size 98

// unit: same source as xb 0x001E4650 (PropSpawnObject::vfunc_41): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// PropSpawnObject::vfunc_41 (0x001E4650, 100 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field88
{
    int sub_005FD310();
};

struct Unk_005FDAE0_4
{
    char pad_00[0x4]; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

extern "C" void __cdecl sub_005FD720(int);

class PropSpawnObject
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
    char m_pad04[0x80];
    int m_Field84; // +0x84
    Field88* m_Field88; // +0x88
    char m_pad8C[0x8];
    int m_Field94; // +0x94
    char m_pad98[0x8];
    int m_FieldA0; // +0xA0
    char m_padA4[0x1];
    unsigned char m_FieldA5; // +0xA5
};

void PropSpawnObject::vfunc_41(int a1, int a2)
{
    int value;
    unsigned char flags;
    int result;
    Unk_005FDAE0_4 *list;
    int ptr;

    sub_005FD720(a1);
    value = m_Field84;
    if (m_FieldA0 > value && value > -1) {
        return;
    }
    flags = m_FieldA5;
    if (!(flags & 1)) {
        m_FieldA5 = (unsigned char)(flags | 2);
        return;
    }
    m_Field94 = (int)m_Field88;
    result = m_Field88->sub_005FD310();
    list = (Unk_005FDAE0_4 *)result;
    ptr = list->unk04;
    if ((unsigned int)list->unk04 < (unsigned int)list->unk08) {
        list->unk04 = ptr + 4;
        if (ptr) {
            *(int *)ptr = (int)this;
        }
    }
}

// ============================================================================
// [VERIFIED] PropSpawnObject::vfunc_01 (0x005FDE80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PropSpawnObject::vfunc_01 (0x005FDE80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005FD920(void);
extern "C" void __cdecl sub_0043CE70(int);

class PropSpawnObject
{
public:
    virtual void vfunc_00();
    virtual PropSpawnObject* vfunc_01(int a1);
};

PropSpawnObject* PropSpawnObject::vfunc_01(int a1)
{
    sub_005FD920();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PropSpawnObject::vfunc_04 (0x005FDEA0, 154 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005FDEA0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005FDEA0.cpp --va 0x005FDEA0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@PropSpawnObject@@|vfunc_04@PropSpawnObject@' --size 154

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PropSpawnObject::vfunc_04 (PC 0x005FDEA0, 154 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005FDEA0 {
    int sub_005FDC10();
};

struct Unk_005FDEA0_2 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
};

struct Unk_005FDEA0_3 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
};

struct Unk_005FDEA0_4 {
    int unk00; /* off 0x0 */
};

extern "C" int DAT_0082BAE0;
extern "C" void __cdecl sub_0043CE70(int);
extern "C" int __cdecl sub_005FD3A0(void);
extern "C" int __stdcall sub_006043A0(int);

class PropSpawnObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x8C];
    int m_Field9C; // +0x9C
    int m_FieldA0; // +0xA0
};

int PropSpawnObject::vfunc_04(int arg0) {
    int result, value0, value1, value2;

    value1 = (int)this;
    value0 = arg0;
    result = sub_006043A0(arg0);
    if (!((unsigned char)arg0))
        return result;
    result = DAT_0082BAE0;
    m_Field9C = result;
    result = sub_005FD3A0();
    value2 = m_Field0C;
    value0 = result;
    result = sub_005FD3A0();
    Unk_005FDEA0_3 *ptr = (Unk_005FDEA0_3 *)result;
    value1 = ptr->unk00;
    result = ptr->unk04;
    Unk_005FDEA0_4 *ptr1;
    Unk_005FDEA0_2 *ptr2;
    Unk_005FDEA0_3 *ptr3 = (Unk_005FDEA0_3 *)value0;
    if (value1 != result) {
        do {
            ptr1 = (Unk_005FDEA0_4 *)value1;
            ptr2 = (Unk_005FDEA0_2 *)ptr1->unk00;
            if (ptr2->unk00 == value2)
                goto L_96;
            value1 += 4;
        } while (value1 != result);
    }
    value2 = result;
L_45:
    if (value2 != ptr3->unk04) {
        ptr1 = (Unk_005FDEA0_4 *)value2;
        result = ptr1->unk00;
        ptr2 = (Unk_005FDEA0_2 *)result;
        value1 = ptr2->unk04;
        m_FieldA0 = value1;
        sub_0043CE70(ptr1->unk00);
        value1 = ptr3->unk04;
        result = (int)&ptr1[1];
        if (result != value1) {
            value2 -= result;
            do {
                ptr1 = (Unk_005FDEA0_4 *)result;
                Unk_005FDEA0_4 *ptr4 = (Unk_005FDEA0_4 *)(value2 + result);
                ptr4->unk00 = ptr1->unk00;
                result += 4;
            } while (result != value1);
        }
        ptr3->unk04 += -4;
    }
    if (!DAT_0082BAE0) {
        value1 = (int)this;
        result = ((Unk_005FDEA0 *)value1)->sub_005FDC10();
    }
    return result;
L_96:
    value2 = value1;
    goto L_45;
}

