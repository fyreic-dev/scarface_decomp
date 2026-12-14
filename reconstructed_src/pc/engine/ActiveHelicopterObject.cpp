// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ActiveHelicopterObject.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 11 of 12 functions matched (91.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_10 (0x006346D0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveHelicopterObject::vfunc_10 (0x002156C0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveHelicopterObject::vfunc_10 (0x006346D0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004DC860();
};

class ActiveHelicopterObject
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
};

void ActiveHelicopterObject::vfunc_10()
{
    ((Object*)(int)this + 1640)->sub_004DC860();
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_03 (0x006346E0, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveHelicopterObject::vfunc_03 (0x002156D0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveHelicopterObject::vfunc_03 (0x006346E0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00638D50(void);

class ActiveHelicopterObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    char m_pad04[0x6E4];
    bool m_Field6E8; // +0x6E8
};

void ActiveHelicopterObject::vfunc_03()
{
    sub_00638D50();
    m_Field6E8 = false;
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_01 (0x00634700, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveBoatObject::vfunc_19 (0x00214BF0), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveHelicopterObject::vfunc_01 (0x00634700, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field660
{
    void sub_004CA660(int);
};

extern "C" void __stdcall sub_0063A650(int);

class ActiveHelicopterObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    char m_pad04[0x65C];
    Field660 m_Field660; // +0x660
};

void ActiveHelicopterObject::vfunc_01(int a1)
{
    sub_0063A650(a1);
    m_Field660.sub_004CA660(a1);
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_18 (0x00634720, 109 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveBoatObject::vfunc_18 (PC 0x00633B10), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x00634720
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveHelicopterObject::vfunc_18 (PC 0x00634720, 109 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

class Class_004CA6E0
{
public:
    Class_004CA6E0(int, int);
    char m_pad00[0x14];
};

class ActiveHelicopterObject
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
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0x34];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    int m_Field660; // +0x660
};

void ActiveHelicopterObject::vfunc_18()
{
    m_Field10 = (int)(new Class_004CA6E0((int)(&m_Field48), (int)(&m_Field660)));
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_09 (0x00634790, 122 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00634790
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// ActiveHelicopterObject::vfunc_09 (PC 0x00634790, 122 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field660
{
    void sub_004CA680();
};

struct Field6D8
{
    void sub_004CB1E0(int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

class ActiveHelicopterObject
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
    void sub_00639CE0();
    char m_pad04[0x3C];
    int m_Field40; // +0x40
    char m_pad44[0x4];
    int m_Field48; // +0x48
    char m_pad4C[0x614];
    Field660 m_Field660; // +0x660
    char m_pad661[0x77];
    Field6D8 m_Field6D8; // +0x6D8
};

void ActiveHelicopterObject::vfunc_09()
{
    Class_0043C730 local_10(13);
    sub_00639CE0();
    m_Field6D8.sub_004CB1E0((int)(&m_Field660), (int)(&m_Field48));
    m_Field40 = (int)(&m_Field6D8);
    m_Field660.sub_004CA680();
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_00 (0x00634900, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ActiveHelicopterObject::vfunc_00 (0x00634900, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00634660(void);
extern "C" void __cdecl sub_0043CE70(int);

class ActiveHelicopterObject
{
public:
    virtual ActiveHelicopterObject* vfunc_00(int a1);
};

ActiveHelicopterObject* ActiveHelicopterObject::vfunc_00(int a1)
{
    sub_00634660();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_07 (0x00634920, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ActiveHelicopterObject::vfunc_07 (0x00215880), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00634920
// what: Runs the base airplane step and sets a flag, clearing it again and notifying the handled object when its physics state bits are set.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00443e60 { void sub_00443E60(); };
struct C_004d1690 { int sub_004D1690(); };
struct C_0063a030 { void sub_0063A030(); };

extern "C" void __fastcall sub_00634920(char* value, int unused)
{
    int ptr2;
    ((C_0063a030*)(int)value)->sub_0063A030();
    *(unsigned char*)((char*)(int)value + 0x6e8) = 1;
    int ptr = (int)((C_004d1690*)(int)value)->sub_004D1690();
    if (ptr != 0) {
        ptr2 = (int)value + 72;
        if (ptr2 != 0) {
            if ((*(unsigned char*)((char*)ptr2 + 0x100) & 3) != 0) {
                *(unsigned char*)((char*)(int)value + 0x6e8) = 0;
                ((C_00443e60*)ptr)->sub_00443E60();
                return;
            }
        }
    }
    return;
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_05 (0x00634960, 105 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a delegated check result and, after success with the required flags, clears a pending flag and runs linked update operations.
// ============================================================================
// bin: pc
// va: 0x00634960
// what: Returns a delegated check result and, after success with the required flags, clears a pending flag and runs linked update operations.
// tool: gpt-6.1-sol
// how: read

class Ptr
{
public:
    void sub_00443E60();
};

struct Blk48
{
    char m_pad00[0x100];
    unsigned char m_100;
};

class Class_00634960
{
public:
    bool sub_00634960(int a1, int a2, int a3, int a4);
    bool sub_00637060(int a1, int a2, int a3, int a4);
    Ptr* sub_004D1690();
    void sub_006392F0();
    char m_pad00[0x48];
    Blk48 m_48;
    char m_pad149[0x6E8 - 0x149];
    unsigned char m_6E8;
};

bool Class_00634960::sub_00634960(int a1, int a2, int a3, int a4)
{
    bool result = sub_00637060(a1, a2, a3, a4);
    if (!result || !m_6E8) return result;
    {
        Ptr* ptr = sub_004D1690();
        if (!ptr) goto done;
        Blk48* value = this ? &m_48 : 0;
        if (value && (value->m_100 & 3)) {
            m_6E8 = 0;
            sub_006392F0();
            ptr->sub_00443E60();
        }
    }
done:
    return result;
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_06 (0x006349D0, 88 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears a pending flag and runs its follow-up step when the check passes and the status bits are set.
// ============================================================================
// bin: pc
// va: 0x006349D0
// what: Clears a pending flag and runs its follow-up step when the check passes and the status bits are set.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_006349D0.cpp --va 0x006349D0 --bin pc --match 'sub_006349D0' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

struct Unk_006349D0 {
    char pad_00[0x100]; /* off 0x000 */
    int unk100;         /* off 0x100 */
};

struct Object {
    void sub_00443E60();
};

extern "C" bool __stdcall sub_00637100(int);

class Class_006349D0 {
  public:
    bool sub_006349D0(int arg0);
    Object *sub_004D1690();
    void sub_006392F0();
    char m_pad00[0x48];     /* off 0x000 */
    Unk_006349D0 m_Field48; /* off 0x048 */
    char m_pad14C[0x59C];   /* off 0x14C */
    bool m_Field6E8;        /* off 0x6E8 */
};

bool Class_006349D0::sub_006349D0(int arg0) {
    bool result;
    Object *obj;
    Unk_006349D0 *subObj;

    result = sub_00637100(arg0);
    if (!result || !m_Field6E8) {
        return result;
    }
    obj = sub_004D1690();
    if (obj) {
        subObj = &m_Field48;
        if (subObj && (subObj->unk100 & 3)) {
            m_Field6E8 = false;
            sub_006392F0();
            obj->sub_00443E60();
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_16 (0x0063ADB0, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves the stored value into a handle with the flag set, names it, and runs the follow-up step on success.
// ============================================================================
// bin: pc
// va: 0x0063ADB0
// what: Resolves the stored value into a handle with the flag set, names it, and runs the follow-up step on success.
// how: read
// tool: gemini-4 (high effort)
extern "C" char DAT_007646A0[];

struct Arg_0063ADB0
{
    int m_00;
    bool m_04;
};

struct Field0C
{
    char m_pad[0xD0];
    int m_D0;
};

extern "C" int __cdecl sub_0049B8C0(const char*);
extern "C" int __cdecl sub_0049C970(Arg_0063ADB0*);

class Class_0063ADB0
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
    void sub_0063ADB0();
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

void Class_0063ADB0::sub_0063ADB0()
{
    if (m_Field0C->m_D0 && !m_Field18)
    {
        Arg_0063ADB0 arg;
        arg.m_00 = m_Field0C->m_D0;
        arg.m_04 = true;
        m_Field18 = sub_0049C970(&arg);
        m_Field14 = sub_0049B8C0(DAT_007646A0);
        if (m_Field18)
            vfunc_17();
    }
}

// ============================================================================
// [VERIFIED] ActiveHelicopterObject::vfunc_17 (0x0063B290, 148 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends this object's member data and current position to the sound system when it has members and a track.
// ============================================================================
// bin: pc
// va: 0x0063B290
// what: Sends this object's member data and current position to the sound system when it has members and a track.
// how: read
// tool: glm
extern "C" char DAT_007646A0[];
extern "C" int __cdecl sub_0049B8C0(char*);
extern "C" void __cdecl sub_0049AED0(int, void*, void*, void*, int, char, int, int, int, int, int, float, int, char);

class C63 {
public:
    char p0[0x14];
    int track;
    int count;
    char p1[0x2c];
    char members[0x230];
    void sub_0063B290();
    void* sub_00636EF0();
};

void C63::sub_0063B290()
{
    char* m = members;
    if (count == 0)
        return;
    if (m == 0)
        return;
    if (track < 0)
        track = sub_0049B8C0(DAT_007646A0);
    int v[3];
    int* p = (int*)sub_00636EF0();
    v[0] = p[0]; v[1] = p[1]; v[2] = p[2];
    sub_0049AED0(count, m + 0x64, v, m + 0x54, *(int*)(m + 0x1ac),
                 m[0x180] & 1, 0, 0, 0, 0, 0,
                 -*(float*)(m + 0x228), -1, m[0x1b4]);
}

