// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAITask_Traffic.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAITask_Traffic::vfunc_00 (0x005553B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Traffic::vfunc_00 (0x005553B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824F00[];

class CarAITask_Traffic
{
public:
    virtual void* vfunc_00();
};

void* CarAITask_Traffic::vfunc_00()
{
    return DAT_00824F00;
}

// ============================================================================
// [VERIFIED] CarAITask_Traffic::vfunc_32 (0x005553D0, 9 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005553D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005553D0.cpp --va 0x005553D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@CarAITask_Traffic@@|vfunc_32@CarAITask_Traffic@' --size 9

// Same machine code as CarAITask_Traffic::vfunc_30 (Proto 0x0012AA60), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Traffic::vfunc_32 (Proto 0x005553D0, 9 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007CE0B4;

class CarAITask_Traffic {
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
    virtual int vfunc_32();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int CarAITask_Traffic::vfunc_32() {
    int value;

    value = DAT_007CE0B4;
    m_Field20 = DAT_007CE0B4;
    return value;
}

// ============================================================================
// [VERIFIED] CarAITask_Traffic::vfunc_01 (0x005553E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Traffic::vfunc_01 (0x005553E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005553C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class CarAITask_Traffic
{
public:
    virtual void vfunc_00();
    virtual CarAITask_Traffic* vfunc_01(int a1);
};

CarAITask_Traffic* CarAITask_Traffic::vfunc_01(int a1)
{
    sub_005553C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CarAITask_Traffic::vfunc_33 (0x00555400, 224 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Counts down a timer and conditionally signals the current task before restarting the delay.
// ============================================================================
// bin: pc
// va: 0x00555400
// what: Counts down a timer and conditionally signals the current task before restarting the delay.
// how: read
// tool: gpt-6.1-sol
extern "C" float DAT_0072F994;
extern "C" float DAT_00746620;
extern "C" float DAT_007CE120;
extern "C" void* __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_006404A0(int);

struct Res_00555400 {
    void* sub_00636650();
};

struct Sub_00555400 {
    char pad0[0x68];
    float f68;
    char pad1[0x78 - 0x6c];
    unsigned char b78;
    void* sub_004DE6E0();
};

struct Obj_00555400 {
    char pad0[0x23c];
    float f23c;
    int sub_004D08A0();
};

struct Mgr_00555400 {
    void sub_0054C210(int);
};

struct G_00555400 {
    void* sub_005755D0();
};

extern "C" G_00555400* DAT_00825A78;

struct Arg_00555400 {
    char pad0[0xc];
    float fc;
};

class Class_00555400 {
public:
    void sub_00555400(Arg_00555400* a1);
    char pad0[0x28];
    int m28;
    int m2c;
    char pad1[0x34 - 0x30];
    float m34;
};

void Class_00555400::sub_00555400(Arg_00555400* a1) {
    Res_00555400* r = (Res_00555400*)sub_00443A00(m2c);
    void* ecx0 = r->sub_00636650();
    if (m34 > DAT_0072F994) {
        m34 = m34 - a1->fc;
    }
    Sub_00555400* esi = (Sub_00555400*)((char*)ecx0 + 0xd0);
    void* ebx = esi->sub_004DE6E0();
    if ((esi->b78 & 2) && ebx) {
        Obj_00555400* o = (Obj_00555400*)ebx;
        if (o->f23c > DAT_00746620) {
            if (o->sub_004D08A0() != 2) {
                if (esi->f68 > DAT_007CE120) {
                    Mgr_00555400* m = (Mgr_00555400*)sub_00443A00(m28);
                    m->sub_0054C210(8);
                    if (m34 <= DAT_0072F994) {
                        void* g = DAT_00825A78->sub_005755D0();
                        if (g) {
                            void* q = ((Res_00555400*)g)->sub_00636650();
                            if ((char*)q + 0x48 == ebx) {
                                sub_006404A0(0x38);
                                m34 = 2.0f;
                            }
                        }
                    }
                }
            }
        }
    }
}

// ============================================================================
// [VERIFIED] CarAITask_Traffic::vfunc_30 (0x005554E0, 62 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005554E0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005554E0.cpp --va 0x005554E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@CarAITask_Traffic@@|vfunc_30@CarAITask_Traffic@' --size 62

// Same machine code as CarAITask_Traffic::vfunc_30 (0x00146F20), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_Traffic::vfunc_30 (0x005554E0, 62 bytes)

struct Unk_005554E0 {
    void sub_0054C020(int);
    void sub_0054C210(int);
    char pad_00[0xB8];       /* off 0x0 */
    int field_B8;            /* off 0xB8 */
    int field_BC;            /* off 0xBC */
    char pad_C0[0xB1];       /* off 0xC0 */
    unsigned char field_171; /* off 0x171 */
};

extern "C" Unk_005554E0 *__cdecl sub_00443A00(int);

class CarAITask_Traffic {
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
};

void CarAITask_Traffic::vfunc_30() {
    Unk_005554E0 *ptr = sub_00443A00(m_Field28);

    ptr->sub_0054C210(2);
    ptr->field_171 |= 8;
    ptr->field_B8 = -1;
    ptr->field_BC = 64;
    ptr->sub_0054C020(0);
}

