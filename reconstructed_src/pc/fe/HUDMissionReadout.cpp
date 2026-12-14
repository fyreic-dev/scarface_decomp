// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDMissionReadout.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_29 (0x005CF7D0, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDMissionReadout::vfunc_29 (0x001A32F0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDMissionReadout::vfunc_29 (0x005CF7D0, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007553D0[];
extern "C" char DAT_007553E8[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005CF430(void);

class HUDMissionReadout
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
    char m_pad04[0x7C];
    int m_Field80; // +0x80
    char m_pad84[0x1C];
    int m_FieldA0; // +0xA0
};

void HUDMissionReadout::vfunc_29()
{
    sub_005CF430();
    if (m_Field80 == 1) {
        m_FieldA0 = sub_00438F20((int)DAT_007553E8);
        return;
    }
    m_FieldA0 = sub_00438F20((int)DAT_007553D0);
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_04 (0x005CF810, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, checks state, and sends update messages to two linked objects.
// ============================================================================
// bin: pc
// va: 0x005CF810
// what: Runs the base update, checks state, and sends update messages to two linked objects.
// tool: claude-haiku
struct S {
    void sub_005A38A0(int a);
};

#define D10(p)                                                                                                         \
    virtual void p##0();                                                                                               \
    virtual void p##1();                                                                                               \
    virtual void p##2();                                                                                               \
    virtual void p##3();                                                                                               \
    virtual void p##4();                                                                                               \
    virtual void p##5();                                                                                               \
    virtual void p##6();                                                                                               \
    virtual void p##7();                                                                                               \
    virtual void p##8();                                                                                               \
    virtual void p##9();
struct VTS {
    D10(a)
    D10(b)
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void m29();
    D10(c)
    D10(d)
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void m59(int a);
    virtual void m60();
};

struct VT7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void m7(int a, int b, int c);
};

struct VT17 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void m17(int a);
};

struct Unk_005CF810 {
    char pad_00[0x6c]; /* off 0x0 */
    int unk6c;         /* off 0x6c */
    int unk70;         /* off 0x70 */
    char pad_74[0x4];  /* off 0x74 */
    int unk78;         /* off 0x78 */
    char pad_7c[0x8];  /* off 0x7c */
    void *unk84;       /* off 0x84 */
    char pad_88[0x10]; /* off 0x88 */
    int unk98;         /* off 0x98 */
    char pad_9c[0x4];  /* off 0x9c */
    void *unkA0;       /* off 0xa0 */
};

extern "C" void __fastcall sub_005CF810(Unk_005CF810 *self, int unused, int arg) {
    ((S *)(void *)self)->sub_005A38A0(arg);
    ((VTS *)(void *)self)->m29();
    ((VTS *)(void *)self)->m59(self->unk98);
    ((VTS *)(void *)self)->m60();
    ((VT7 *)self->unk84)->m7(self->unk78, (int)&self->unk6c, (int)&self->unk70);
    if (self->unkA0 != 0) {
        ((VT17 *)self->unkA0)->m17(0);
    }
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_30 (0x005CF880, 115 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies a label from the input and displays it when nonempty before updating the base.
// ============================================================================
// bin: pc
// va: 0x005CF880
// what: Copies a label from the input and displays it when nonempty before updating the base.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" void __cdecl sub_006DE9B0(int, int, int);
extern "C" unsigned int __cdecl strlen(const char*);

struct V {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(int, int, int);
};

struct Obj {
    char pad0[0x70];
    int m70;
    char pad1[0x2c];
    int ma0;
    char ma4[4];
    void sub_005A3A80(int);
    void sub_005CF880(int a1);
};

void Obj::sub_005CF880(int a1) {
    char* edi = *(char**)(a1 + 4);
    char* ebx = (char*)this + 0xa4;
    sub_006DE9B0((int)ebx, (int)(edi + 8), 0x20);
    edi += 0x28;
    sub_006DE9B0((int)&m70, (int)edi, 4);
    if (ma0 != 0) {
        unsigned int len = strlen(ebx);
        if (len != 0) {
            ((V*)ma0)->v39((int)ebx, 0, 0);
        }
    }
    sub_005A3A80(a1);
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_31 (0x005CF900, 81 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a small record, copies two blocks of data into it, and stores it on this object.
// ============================================================================
// bin: pc
// va: 0x005CF900
// what: Creates a small record, copies two blocks of data into it, and stores it on this object.
// tool: claude-haiku
extern "C" void* __cdecl sub_0043CE20(unsigned int size, int flag);
extern "C" void __cdecl sub_006DE9B0(void* dst, void* src, unsigned int n);

struct Blk {
    Blk* sub_005CF750();
};

struct Self {
    char pad00[0x4c];
    int m4c;
    char pad50[0x70 - 0x50];
    char m70[4];
    char pad74[0xa4 - 0x74];
    char mA4[0x20];
    void sub_005A40D0();
};

extern "C" void __fastcall sub_005CF900(Self* self, int unused)
{
    void* p = sub_0043CE20(0x2c, 7);
    char* e;
    if (p) {
        e = (char*)((Blk*)p)->sub_005CF750();
    } else {
        e = 0;
    }
    sub_006DE9B0(e + 8, self->mA4, 0x20);
    sub_006DE9B0(e + 0x28, self->m70, 4);
    self->m4c = (int)e;
    self->sub_005A40D0();
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_59 (0x005CFAF0, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the float alpha, as a byte, to the parts at +0x74 and +0xA0 when they are set.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005CFAF0.cpp --va 0x005CFAF0 --bin pc --match '?sub_005CFAF0@'
// bin: pc
// va: 0x005CFAF0
// what: Passes the float alpha, as a byte, to the parts at +0x74 and +0xA0 when they are set.
// how: clean room, written from docs/cleanroom/SPEC-051-hud-members-weapons-timer-trackables-and-dialogs.md
// tool: claude-opus-5-5

class HUDElementPart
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
    virtual void vfunc_29(unsigned char alpha);
};

class Class_005CFAF0
{
public:
    void sub_005CFAF0(float alpha);
    char m_pad00[0x10];
    char m_pad10[0x74 - 0x10];
    HUDElementPart* m_Field74;      // +0x74
    char m_pad78[0xA0 - 0x78];
    HUDElementPart* m_FieldA0;      // +0xA0
};

void Class_005CFAF0::sub_005CFAF0(float alpha)
{
    if (m_Field74)
        m_Field74->vfunc_29((unsigned char)alpha);
    if (m_FieldA0)
        m_FieldA0->vfunc_29((unsigned char)alpha);
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_00 (0x005CFE10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDMissionReadout::vfunc_00 (0x005CFE10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829798[];

class HUDMissionReadout
{
public:
    virtual void* vfunc_00();
};

void* HUDMissionReadout::vfunc_00()
{
    return DAT_00829798;
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_00 (0x005CFE30, 101 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005CFE30
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CFE30.cpp --va 0x005CFE30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@HUDMissionReadout@@|vfunc_00@HUDMissionReadout@' --size 101

// unit: byte twin of xb 0x001A3330 (HUDMissionReadout::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// HUDMissionReadout::vfunc_00 (0x001A3330, 101 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005CFE30 {
    int sub_005CF960(int arg0);
};

struct Unk_005CFE30_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int arg0);
};

struct Unk_005CFE30_3 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

class HUDMissionReadout {
  public:
    virtual int vfunc_00(int a1, int a2);
    int m_Field04; // +0x04
    char m_pad08[0x14];
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
    char m_pad24[0x8];
    int m_Field2C; // +0x2C
};

int HUDMissionReadout::vfunc_00(int arg0, int arg1) {
    int result = arg0;
    Unk_005CFE30_3 *ptr = (Unk_005CFE30_3 *)arg1;

    if (arg0 != 24) {
        if (arg0 != 27) {
            if (arg0 == m_Field2C) {
                int value = ptr->unk08;
                m_Field04 = value;
                result = ((Unk_005CFE30_2 *)m_Field20)->vfunc_03(value);
                *(unsigned char *)((char *)this - 0x4) |= 1;
                return result;
            }
        } else if (m_Field1C == 2) {
            return ((Unk_005CFE30 *)((char *)this - 0x64))->sub_005CF960(ptr->unk08);
        }
    } else if (m_Field1C == 1) {
        return ((Unk_005CFE30 *)((char *)this - 0x64))->sub_005CF960(ptr->unk08);
    }
    return result;
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_35 (0x005CFEA0, 179 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true if an early check passes; else sends one of two messages chosen by state, then returns false.
// ============================================================================
// bin: pc
// va: 0x005CFEA0
// what: Returns true if an early check passes; else sends one of two messages chosen by state, then returns false.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005CFEA0.cpp --va 0x005CFEA0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005CFEA0 --size 179

// unit: same source as xb 0x001A0850 (sub_001A0850): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_005CFEA0 (0x001A0850, 183 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00430580(int, int);
    void sub_00430920(int, int, int);
    void sub_004309D0(int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" bool __stdcall sub_005A3AF0(int, int, int);

class Class_005CFEA0 {
  public:
    bool sub_005CFEA0(int a1, int a2, int a3);
    void sub_005CF960(int);
    char m_pad00[0x64];
    int m_Field64; // +0x64
    char m_pad68[0x18];
    int m_Field80; // +0x80
};

bool Class_005CFEA0::sub_005CFEA0(int a1, int a2, int a3) {
    Object *ptr;

    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    ptr = (Object *)sub_00430570();
    if ((unsigned char)a1) {
        if (m_Field80 == 1) {
            ptr->sub_00430920(24, (int)(&m_Field64), 0);
            sub_005CF960(ptr->sub_00430580(24, 0));
            return false;
        }
        ptr->sub_00430920(27, (int)(&m_Field64), 0);
        sub_005CF960(ptr->sub_00430580(27, 0));
        return false;
    }
    if (m_Field80 == 1) {
        ptr->sub_004309D0(24, (int)(&m_Field64));
    } else {
        ptr->sub_004309D0(27, (int)(&m_Field64));
    }
    sub_005CF960(-1);
    return false;
}

// ============================================================================
// [VERIFIED] HUDMissionReadout::vfunc_44 (0x005CFF60, 101 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets the mission readout when the selected source reports a negative value, otherwise activates the requested element.
// ============================================================================
// bin: pc
// va: 0x005CFF60
// what: Resets the mission readout when the selected source reports a negative value, otherwise activates the requested element.
// tool: gpt-6.1-sol
// how: read

extern "C" int __stdcall sub_00430570(int a, int b);

class Obj_005CFF60
{
public:
    int sub_00430580();
};

class HUDTrackable
{
public:
    unsigned char ActivateElement(int a);
};

class HUDMissionReadout : public HUDTrackable
{
public:
    bool sub_005CFF60(int a1);
    void sub_005CF960(int a);
    char m_pad00[0x80];
    int m_Field80; // +0x80
};

bool HUDMissionReadout::sub_005CFF60(int a1)
{
    if (m_Field80 == 1) {
        Obj_005CFF60* o = (Obj_005CFF60*)sub_00430570(0x18, 0);
        if (o->sub_00430580() < 0) {
            sub_005CF960(-1);
            return true;
        }
    } else {
        Obj_005CFF60* o = (Obj_005CFF60*)sub_00430570(0x1b, 0);
        if (o->sub_00430580() < 0) {
            sub_005CF960(-1);
            return true;
        }
    }
    return ActivateElement(a1);
}

