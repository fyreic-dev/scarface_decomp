// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FireObject.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FireObject::vfunc_00 (0x0059BC30, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FireObject::vfunc_00 (0x0059BC30, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082749C[];

class FireObject
{
public:
    virtual void* vfunc_00();
};

void* FireObject::vfunc_00()
{
    return DAT_0082749C;
}

// ============================================================================
// [VERIFIED] FireObject::vfunc_04 (0x0059BC40, 143 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0059BC40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0059BC40.cpp --va 0x0059BC40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@FireObject@@|vfunc_04@FireObject@' --size 143

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// FireObject::vfunc_04 (PC 0x0059BC40, 143 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field74 {
    void sub_00435F30(int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730 {
  public:
    Class_0043C730(int a1) {
        sub_0043C710(a1);
    }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

int __cdecl sub_00443A00(int);

class FireObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
    char m_pad04[0x30];
    int m_Field34; // +0x34
    char m_pad38[0x3C];
    Field74 m_Field74; // +0x74
    char m_pad75[0x17];
    int m_Field8C; // +0x8C
};

void FireObject::vfunc_04(int a1) {
    Class_0043C730 value(14);
    sub_004444D0(a1);
    if (sub_00443A00(m_Field8C)) {
        if (*(unsigned char *)(sub_00443A00(m_Field8C) + 34)) {
            m_Field74.sub_00435F30((int)(&m_Field34));
        }
    }
}

// ============================================================================
// [VERIFIED] FireObject::vfunc_29 (0x0059BE10, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores a three-value vector in this object and notifies its secondary component when the linked object has a flag set.
// ============================================================================
// bin: pc
// va: 0x0059BE10
// what: Stores a three-value vector in this object and notifies its secondary component when the linked object has a flag set.
// how: read
// tool: glm
// verify: python portal/verify.py x --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
extern "C" int* __cdecl sub_00443A00(int);

struct F74 {
    void sub_00435F30(void*);
};

class C59 {
public:
    void m(const int* a1);
    char p0[0x34];
    int f34;
    char p38[0x2c];
    int f64, f68, f6c;
    char p70[4];
    F74 f74;
    char p78[0x14];
    int f8c;
};

void C59::m(const int* a1)
{
    int* d = (int*)((char*)this + 0x64);
    d[0] = a1[0];
    d[1] = a1[1];
    d[2] = a1[2];
    if (sub_00443A00(f8c) != 0) {
        if (*(char*)((char*)sub_00443A00(f8c) + 0x22) != 0)
            f74.sub_00435F30(&f34);
    }
}

// ============================================================================
// [VERIFIED] FireObject::vfunc_30 (0x0059BE60, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0059BE60
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0059BE60.cpp --va 0x0059BE60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@FireObject@@|vfunc_30@FireObject@' --size 69

// Same machine code as FireObject::vfunc_32 (PC 0x0059BEB0), which was matched first;
// its addresses and names were swapped for this function's.
// unit: same source as xb 0x001883C0 (FireObject::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Field74 {
    void sub_00435F30(int);
};

struct Unk_0059BE60 {
    char pad_00[0x22]; /* off 0x0 */
    bool unk22;        /* off 0x22 */
};

extern "C" void __stdcall sub_00442160(int);
extern "C" Unk_0059BE60 *__cdecl sub_00443A00(int);

class FireObject {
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
    char m_pad04[0x30];
    int m_Field34; // +0x34
    char m_pad38[0x3C];
    Field74 m_Field74; // +0x74
    char m_pad75[0x17];
    int m_Field8C; // +0x8C
};

void FireObject::vfunc_30(int arg0) {
    sub_00442160(arg0);
    if (sub_00443A00(m_Field8C) && sub_00443A00(m_Field8C)->unk22) {
        m_Field74.sub_00435F30((int)(&m_Field34));
    }
}

// ============================================================================
// [VERIFIED] FireObject::vfunc_32 (0x0059BEB0, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0059BEB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0059BEB0.cpp --va 0x0059BEB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@FireObject@@|vfunc_32@FireObject@' --size 69

// unit: same source as xb 0x001883C0 (FireObject::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Field74 {
    void sub_00435F30(int);
};

struct Unk_0059BEB0 {
    char pad_00[0x22]; /* off 0x0 */
    bool unk22;        /* off 0x22 */
};

extern "C" void __stdcall sub_00442090(int);
extern "C" Unk_0059BEB0 *__cdecl sub_00443A00(int);

class FireObject {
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
    virtual void vfunc_32(int a1);
    char m_pad04[0x30];
    int m_Field34; // +0x34
    char m_pad38[0x3C];
    Field74 m_Field74; // +0x74
    char m_pad75[0x17];
    int m_Field8C; // +0x8C
};

void FireObject::vfunc_32(int arg0) {
    sub_00442090(arg0);
    if (sub_00443A00(m_Field8C) && sub_00443A00(m_Field8C)->unk22) {
        m_Field74.sub_00435F30((int)(&m_Field34));
    }
}

// ============================================================================
// [VERIFIED] FireObject::vfunc_01 (0x0059C3E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FireObject::vfunc_01 (0x0059C3E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0059BF60(void);
extern "C" void __cdecl sub_0043CE70(int);

class FireObject
{
public:
    virtual void vfunc_00();
    virtual FireObject* vfunc_01(int a1);
};

FireObject* FireObject::vfunc_01(int a1)
{
    sub_0059BF60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

