// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericTextScroller.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericTextScroller::vfunc_00 (0x005A3260, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericTextScroller::vfunc_00 (0x005A3260, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A2ED0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericTextScroller
{
public:
    virtual GenericTextScroller* vfunc_00(int a1);
};

GenericTextScroller* GenericTextScroller::vfunc_00(int a1)
{
    sub_005A2ED0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericTextScroller::vfunc_01 (0x005A3280, 128 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a timed effect by an input step and fires a callback when its timer passes the limit.
// ============================================================================
// bin: pc
// va: 0x005A3280
// what: Advances a timed effect by an input step and fires a callback when its timer passes the limit.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A3280.cpp --va 0x005A3280 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@GenericTextScroller@@|vfunc_01@GenericTextScroller@' --size 128

extern "C" float DAT_0073eb60;
extern "C" float DAT_0074db44;
extern "C" float DAT_00763ffc;

struct Unk_005A3280 {
    char pad_00[0x48];      /* off 0x0 */
    float unk48;            /* off 0x48 */
    volatile float unk4C;   /* off 0x4c */
    unsigned short unk50;   /* off 0x50 */
    unsigned char unk52;    /* off 0x52 */
    unsigned char unk53;    /* off 0x53 */
    float unk54;            /* off 0x54 */
};

class Foo {
public:
    void sub_005A2F60(unsigned short v);
    void fn(const float* p);
};

void Foo::fn(const float* p)
{
    Unk_005A3280* self = (Unk_005A3280*)this;
    if (self->unk52 == 0)
        return;
    float val = p[2];
    float sum = val + self->unk4C;
    self->unk4C = sum;
    if (self->unk53 != 0) {
        if (sum > DAT_0073eb60) {
            sub_005A2F60(self->unk50);
            self->unk4C = 0;
        }
        return;
    }
    if (sum >= self->unk48) {
        self->unk53 = 1;
        self->unk4C = 0;
        self->unk54 = 1.0f;
    }
    float value = self->unk54 - self->unk4C * DAT_0074db44;
    self->unk54 = value;
    if (value < DAT_00763ffc)
        self->unk54 = 1.0f;
}

// ============================================================================
// [VERIFIED] GenericTextScroller::vfunc_02 (0x005A3300, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears a flag, sets a scalar to one, advances a counter with a reset to twelve at its limit and forwards its negated integer value.
// ============================================================================
// bin: pc
// va: 0x005A3300
// what: Clears a flag, sets a scalar to one, advances a counter with a reset to twelve at its limit and forwards its negated integer value.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_007495EC;
extern "C" float DAT_0074DB10;

class Class_005A3300 {
  public:
    void sub_005A3300();
    void sub_005A2F60(short a);
    char m_pad00[0x4C]; /* off 0x0 */
    float m_Field4C;    /* off 0x4C */
    char m_pad50[0x3];  /* off 0x50 */
    bool m_Field53;     /* off 0x53 */
    float m_Field54;    /* off 0x54 */
};

class Class_005A3300_view {
  public:
    char m_pad00[0x54];       /* off 0x0 */
    volatile float m_Field54; /* off 0x54 */
};

void Class_005A3300::sub_005A3300() {
    Class_005A3300_view *view = (Class_005A3300_view *)this;
    float v = view->m_Field54;
    m_Field53 = false;
    v = v + DAT_007495EC;
    m_Field4C = 1.0f;
    m_Field54 = v;
    if (m_Field54 >= DAT_0074DB10) {
        m_Field54 = 12.0f;
    }
    sub_005A2F60(-(int)m_Field54);
}

// ============================================================================
// [VERIFIED] GenericTextScroller::vfunc_03 (0x005A3350, 64 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears a flag, sets a scalar to one, advances a counter with a reset to twelve at its limit and forwards the counter as a byte.
// ============================================================================
// bin: pc
// va: 0x005A3350
// what: Clears a flag, sets a scalar to one, advances a counter with a reset to twelve at its limit and forwards the counter as a byte.
// tool: claude-haiku
// how: read

extern "C" float DAT_007495EC;
extern "C" float DAT_0074DB10;

class Class_005A3350 {
  public:
    void sub_005A3350();
    void sub_005A2F60(unsigned char arg0);
    char pad_00[0x4c];      /* off 0x0 */
    int field_4C;           /* off 0x4C */
    char pad_50[3];         /* off 0x50 */
    unsigned char field_53; /* off 0x53 */
    float field_54;         /* off 0x54 */
};

void Class_005A3350::sub_005A3350() {
    volatile Class_005A3350 *self = this;
    float value = self->field_54;
    field_53 = 0;
    value = value + DAT_007495EC;
    field_4C = (int)0x3f800000;
    field_54 = value;
    if (value >= DAT_0074DB10) {
        field_54 = 12.0f;
    }
    sub_005A2F60((unsigned char)field_54);
}

