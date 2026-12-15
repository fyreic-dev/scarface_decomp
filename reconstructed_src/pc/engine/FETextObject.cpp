// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FETextObject.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FETextObject::vfunc_00 (0x00437BD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FETextObject::vfunc_00 (0x00437BD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C3DC[];

class FETextObject
{
public:
    virtual void* vfunc_00();
};

void* FETextObject::vfunc_00()
{
    return DAT_0080C3DC;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_33 (0x00437BE0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FEObject::vfunc_31 (Proto 0x000209E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00437BE0
// what: Sets a pair of coordinates on the menu object's drawable and refreshes it.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual int Unk_08();
};

struct C_00673720 { void sub_00673720(unsigned int, unsigned int); };

extern "C" void __fastcall sub_00437BE0(char* value, int unused, int value2, int value3)
{
    ((C_00673720*)*(int*)((char*)(int)value + 0x20))->sub_00673720((unsigned int)(int)(short)value2, (unsigned int)(int)(short)value3);
    ((VObject*)*(int*)((char*)(int)value + 0x20))->Unk_08();
    return;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_45 (0x00437C10, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437C10.cpp --va 0x00437C10 --bin pc --match 'vfunc_45@FETextObject@@|vfunc_45@FETextObject@'
// bin: pc
// va: 0x00437C10
// unit: byte twin of xb 0x00022D80 (FETextObject::vfunc_45): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FETextObject::vfunc_45 (0x00022D80, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field28
{
    void sub_006735F0();
};

class FETextObject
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
    char m_pad04[0x24];
    Field28* m_Field28; // +0x28
};

void FETextObject::vfunc_45()
{
    m_Field28->sub_006735F0();
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_35 (0x00437C20, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as FETextObject::vfunc_35 (0x00022D90), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00437C20
// what: Sets two values (such as a size) on the menu text object's second child element and refreshes that element.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual int Unk_08();
};

struct C_006736a0 { void sub_006736A0(unsigned int, unsigned int); };

extern "C" void __fastcall sub_00437C20(char* value, int unused, int value2, int value3)
{
    ((C_006736a0*)*(int*)((char*)(int)value + 0x28))->sub_006736A0((unsigned int)(int)(short)value2, (unsigned int)(int)(short)value3);
    ((VObject*)*(int*)((char*)(int)value + 0x28))->Unk_08();
    return;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_42 (0x00437C50, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks the object at +0x28 (0x2493D0) and returns its answer; 0 when there is none.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437C50.cpp --va 0x00437C50 --bin pc --match 'vfunc_42@FETextObject'
// bin: pc
// va: 0x00437C50
// what: Asks the object at +0x28 (0x2493D0) and returns its answer; 0 when there is none.
// how: twin
// unit: byte twin of xb 0x00022DC0 (xb_00022DC0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class Class_00673D30
{
public:
    int sub_00673D30();
};

class FETextObject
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
    virtual int vfunc_42();
    char m_pad04[0x24];
    Class_00673D30* m_Field28;   // +0x28
};

int FETextObject::vfunc_42()
{
    int result = 0;
    Class_00673D30* p = m_Field28;
    if (p) {
        result = p->sub_00673D30();
    }
    return result;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_43 (0x00437C60, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437C60.cpp --va 0x00437C60 --bin pc --match 'vfunc_43@FETextObject@@|vfunc_43@FETextObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00437C60
// unit: same source as xb 0x00022DD0 (FETextObject::vfunc_43): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// FETextObject::vfunc_43 (0x00022DD0, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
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

struct Field28
{
    void sub_006741B0();
};

class FETextObject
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
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
    bool m_Field24; // +0x24
    char m_pad25[0x3];
    Field28* m_Field28; // +0x28
};

void FETextObject::vfunc_43()
{
    m_Field28->sub_006741B0();
    if (m_Field24) {
        m_Field20->vfunc_08();
        return;
    }
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_47 (0x00437C80, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437C80.cpp --va 0x00437C80 --bin pc --match 'vfunc_47@FETextObject@@|vfunc_47@FETextObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00437C80
// unit: same source as xb 0x00022DF0 (FETextObject::vfunc_47): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// FETextObject::vfunc_47 (0x00022DF0, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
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

struct Field28
{
    void sub_00673960(int);
};

class FETextObject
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
    virtual void vfunc_47(int a1);
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
    bool m_Field24; // +0x24
    char m_pad25[0x3];
    Field28* m_Field28; // +0x28
    int m_Field2C; // +0x2C
};

void FETextObject::vfunc_47(int a1)
{
    m_Field2C = a1;
    m_Field28->sub_00673960(a1);
    if (m_Field24) {
        m_Field20->vfunc_08();
    }
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_44 (0x00437CB0, 45 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets two values on the menu text object's first child element when it exists, refreshing it when the refresh flag is set.
// ============================================================================
// bin: pc
// va: 0x00437CB0
// what: Sets two values on the menu text object's first child element when it exists, refreshing it when the refresh flag is set.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437CB0.cpp --va 0x00437CB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@FETextObject@@|vfunc_44@FETextObject@' --size 45

// unit: same source as xb 0x000231A0 (sub_000231A0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Field20 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    void sub_00673790(int, int);
};

class Class_00437CB0 {
  public:
    void sub_00437CB0(int arg0, int arg1);
    char m_pad00[0x20]; // +0x00
    Field20 *m_Field20; // +0x20
    bool m_Field24;     // +0x24
};

void Class_00437CB0::sub_00437CB0(int arg0, int arg1) {
    if (m_Field20) {
        m_Field20->sub_00673790((short)arg0, (short)arg1);
        if (m_Field24) {
            m_Field20->vfunc_08();
        }
    }
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_40 (0x00438550, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances to the next item in a list, wrapping to the first at the end, and notifies the component if flagged.
// ============================================================================
// bin: pc
// va: 0x00438550
// what: Advances to the next item in a list, wrapping to the first at the end, and notifies the component if flagged.
// how: read
// tool: claude-haiku
// sub_00438550 (0x00438550, 55 bytes)

struct Field20_00438550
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

class Obj28_00438550
{
public:
    void sub_00673960(int a1);
    char m_pad00[0x38];
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    char m_pad40[0x10];
    short m_Field50; // +0x50
};

class Class_00438550
{
public:
    void sub_00438550();
    char m_pad00[0x20];
    Field20_00438550* m_Field20; // +0x20
    bool m_Field24; // +0x24
    char m_pad25[0x3];
    Obj28_00438550* m_Field28; // +0x28
    int m_Field2C; // +0x2C
};

void Class_00438550::sub_00438550()
{
    Obj28_00438550* p = m_Field28;
    int n = p->m_Field50 + 1;
    int cnt = (p->m_Field3C - p->m_Field38) >> 2;
    if (n >= cnt) {
        n = 0;
    }
    p->sub_00673960(n);
    if (m_Field24) {
        m_Field20->vfunc_08();
    }
    m_Field2C = n;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_41 (0x00438590, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Steps back to the previous item in a list, wrapping to the last one, and notifies the component if flagged.
// ============================================================================
// bin: pc
// va: 0x00438590
// what: Steps back to the previous item in a list, wrapping to the last one, and notifies the component if flagged.
// how: read
// tool: claude-haiku
class Vfn_00438590
{
public:
    virtual void vfunc_00(void);
    virtual void vfunc_01(void);
    virtual void vfunc_02(void);
    virtual void vfunc_03(void);
    virtual void vfunc_04(void);
    virtual void vfunc_05(void);
    virtual void vfunc_06(void);
    virtual void vfunc_07(void);
    virtual void vfunc_08(void);
};

struct Obj_00438590
{
    void sub_00673960(int n);
    char pad00[0x38];
    int m_Field38;
    int m_Field3C;
    char pad40[0x10];
    short m_Field50;
};

class Class_00438590
{
public:
    void sub_00438590(void);
    char m_pad00[0x20];
    Vfn_00438590 *m_Field20; // +0x20
    bool m_Field24;          // +0x24
    char m_pad25[0x3];
    Obj_00438590 *m_Field28; // +0x28
    int m_Field2C;           // +0x2C
};

void Class_00438590::sub_00438590(void)
{
    int n;
    Obj_00438590 *b = m_Field28;
    n = b->m_Field50 - 1;
    if (n < 0) {
        n = (b->m_Field3C - b->m_Field38) >> 2;
        n = n - 1;
    }
    b->sub_00673960(n);
    if (m_Field24) {
        m_Field20->vfunc_08();
    }
    m_Field2C = n;
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_39 (0x00438800, 155 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Converts text into a 512-unit Unicode buffer with an optional fallback, then passes it to the text setter when allowed.
// ============================================================================
// bin: pc
// va: 0x00438800
// what: Converts text into a 512-unit Unicode buffer with an optional fallback, then passes it to the text setter when allowed.
// tool: gpt-6.1-sol
// how: read

extern "C" unsigned __cdecl strlen(const char *);
extern "C" bool __cdecl sub_00438DB0(const char *, unsigned short *, int);
extern "C" char DAT_0072FC64[];

namespace p3d {
int __cdecl sub_006763A0(const char *, unsigned short *, int);
}

class Class_004384D0 {
  public:
    void sub_004384D0(unsigned short *, bool);
};

class Obj_00438800 {
  public:
    char m_pad00[0x38];
    int m_Field38;
    int m_Field3C;
};

struct Frame_00438800 {
    int len;
    unsigned short buf[0x200];
};

class Class_00438800 {
  public:
    void sub_00438800(const char *text, int unused, bool flag);
    char m_pad00[0x28];
    Obj_00438800 *m_Field28;
};

void Class_00438800::sub_00438800(const char *text, int unused, bool flag) {
    Obj_00438800 *o = m_Field28;
    if (!o)
        return;
    int n = (o->m_Field3C - o->m_Field38) & ~3;
    if (n > 4)
        return;
    Frame_00438800 f;
    f.len = strlen(text);
    if (f.len) {
        if (!sub_00438DB0(text, f.buf, 0x200) && !flag) {
            p3d::sub_006763A0((const char *)DAT_0072FC64, f.buf, 0x200);
        }
    } else {
        p3d::sub_006763A0(text, f.buf, 0x200);
    }
    ((Class_004384D0 *)this)->sub_004384D0(f.buf, flag);
}

// ============================================================================
// [VERIFIED] FETextObject::vfunc_46 (0x00700200, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// FETextObject::vfunc_46 (PC 0x00700200, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FETextObject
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
    virtual int vfunc_46();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

int FETextObject::vfunc_46()
{
    return m_Field2C;
}

