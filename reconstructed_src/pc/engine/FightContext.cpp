// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FightContext.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FightContext::vfunc_05 (0x00434A80, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00434A80.cpp --va 0x00434A80 --bin pc --match 'vfunc_05@FightContext@@|vfunc_05@FightContext@'
// bin: pc
// va: 0x00434A80
// unit: byte twin of xb 0x00021930 (FightContext::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FightContext::vfunc_05 (0x00021930, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_0040AAE0(int);
};

class FightContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void FightContext::vfunc_05()
{
    if (m_Field10) {
        m_Field10->sub_0040AAE0(0);
    }
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_09 (0x00434AD0, 39 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00434AD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00434AD0.cpp --va 0x00434AD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@FightContext@@|vfunc_09@FightContext@' --size 39

// unit: byte twin of xb 0x00021980 (FightContext::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Field0C
{
    int sub_00402D20();
};

extern "C" char DAT_00731054[];
extern "C" void __cdecl sub_00491A70(int, int, int);

class FightContext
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
    virtual void vfunc_09(int a1);
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
};

void FightContext::vfunc_09(int a1)
{
    int value;

    value = m_Field0C->sub_00402D20();
    if (a1 && *(char*)a1) {
        sub_00491A70((int)DAT_00731054, value, a1);
    }
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_07 (0x00434B80, 89 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns whether every active entry in the list reports success on its completion check.
// ============================================================================
// bin: pc
// va: 0x00434B80
// what: Returns whether every active entry in the list reports success on its completion check.
// tool: claude-haiku
class Obj_00434B80
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool v04();
    virtual bool v05();
};

class Container_00434B80
{
public:
    Obj_00434B80* sub_006450E0(int i);
    int m_Field00; // +0x00
};

class Class_00434B80
{
public:
    bool sub_00434B80();
    char m_pad00[0x14];
    Container_00434B80* m_Field14; // +0x14
};

bool Class_00434B80::sub_00434B80()
{
    bool res = true;
    Container_00434B80* p = m_Field14;
    if (p != 0) {
        int n = p->m_Field00;
        for (int i = 0; i < n; i++) {
            Obj_00434B80* o = p->sub_006450E0(i);
            if (o != 0) {
                if (o->v05()) {
                    if (!o->v04()) {
                        res = false;
                    }
                }
            }
        }
    }
    return res;
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_10 (0x00434BE0, 75 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00434BE0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00434BE0.cpp --va 0x00434BE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@FightContext@@|vfunc_10@FightContext@' --size 75

// unit: byte twin of xb 0x00021A60 (FightContext::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00434BE0 {
    char pad_00[8];      /* off 0x00 */
    int unk08;           /* off 0x08 */
    Unk_00434BE0 *unk0C; /* off 0x0C */
};

struct Object {
    int sub_0041D400();
};

extern "C" char DAT_00735280[];
extern "C" int __cdecl sub_006683B0(int);

class FightContext {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int);
    virtual void vfunc_09(int);
    virtual void vfunc_10(int a1);
};

void FightContext::vfunc_10(int arg0) {
    int obj = vfunc_08(arg0);
    if (obj) {
        vfunc_09(((Object *)obj)->sub_0041D400());
    }
    Unk_00434BE0 *ptr = ((Unk_00434BE0 *)arg0)->unk0C;
    if (ptr) {
        int value = ptr->unk08;
        if (value != sub_006683B0((int)DAT_00735280)) {
            vfunc_10((int)ptr);
        }
    }
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_11 (0x00434C30, 79 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00434C30
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00434C30.cpp --va 0x00434C30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@FightContext@@|vfunc_11@FightContext@' --size 79

// unit: byte twin of xb 0x00021AB0 (FightContext::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FightContext::vfunc_11 (0x00021AB0, 79 bytes)

extern "C" char DAT_00735280[];
extern "C" int __cdecl sub_006683B0(int);

struct Object {
    int sub_006E6420();
};

struct Unk_00434C30 {
    char pad_00[0x8];    /* off 0x0 */
    int unk08;           /* off 0x8 */
    Unk_00434C30 *unk0C; /* off 0xC */
};

class FightContext {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int);
    virtual void vfunc_09(int);
    virtual void vfunc_10();
    virtual void vfunc_11(int a1);
};

void FightContext::vfunc_11(int arg0) {
    Unk_00434C30 *ptr = (Unk_00434C30 *)arg0;
    Unk_00434C30 *field0C = ptr->unk0C;
    int value;

    if (field0C) {
        value = field0C->unk08;
        if (value != sub_006683B0((int)DAT_00735280)) {
            vfunc_11((int)field0C);
        }
    }

    Object *obj = (Object *)vfunc_08(arg0);
    if (obj) {
        vfunc_09(obj->sub_006E6420());
    }
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_03 (0x00434CA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FightContext::vfunc_03 (0x00434CA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00434B00(void);
extern "C" void __cdecl sub_0043CE70(int);

class FightContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual FightContext* vfunc_03(int a1);
};

FightContext* FightContext::vfunc_03(int a1)
{
    sub_00434B00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_08 (0x00434CC0, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the first non-empty result found by looking up each item in the object's list, or 0 if none.
// ============================================================================
// bin: pc
// va: 0x00434CC0
// what: Returns the first non-empty result found by looking up each item in the object's list, or 0 if none.
// how: read
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00434CC0.cpp --va 0x00434CC0 --bin pc --match 'sub_00434CC0'
// unit: byte twin of xb 0x00021A20 (sub_00021A20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" char DAT_007BA5B4[];
extern "C" char DAT_007BD480[];
extern "C" char DAT_007BD4AC[];
extern "C" char DAT_007BD4C8[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Unk_00434CC0 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
    int *unk30;        /* off 0x30 */
};

int __stdcall sub_00434CC0(int arg0) {
    Unk_00434CC0 *obj = (Unk_00434CC0 *)sub_007027CC(arg0, 0, (int)DAT_007BD4AC, (int)DAT_007BD4C8, 0);
    if (obj != 0) {
        int count = obj->unk2C;
        for (int i = 0; i < count; i++) {
            int ptr = obj->unk30[i];
            int result = sub_007027CC(ptr, 0, (int)DAT_007BA5B4, (int)DAT_007BD480, 0);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] FightContext::vfunc_04 (0x004979D0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004979D0.cpp --va 0x004979D0 --bin pc --match 'vfunc_04@FightContext@@|vfunc_04@FightContext@'
// bin: pc
// va: 0x004979D0
// unit: byte twin of xb 0x00075710 (FightContext::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FightContext::vfunc_04 (0x00075710, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FightContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

int FightContext::vfunc_04()
{
    return m_Field14;
}

