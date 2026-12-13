// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionOrConditional.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionOrConditional::vfunc_05 (0x0052B750, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionOrConditional::vfunc_05 (Proto 0x00104710), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionOrConditional::vfunc_05 (Proto 0x0052B750, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AIActionOrConditional
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0x14];
    bool m_Field18; // +0x18
};

void AIActionOrConditional::vfunc_05()
{
    m_Field18 = false;
}

// ============================================================================
// [VERIFIED] AIActionOrConditional::vfunc_01 (0x0052B760, 160 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably combines two child query results into a small three-state code kept in a byte field, with a fallback path.
// ============================================================================
// bin: pc
// va: 0x0052B760
// what: Probably combines two child query results into a small three-state code kept in a byte field, with a fallback path.
// how: read
// tool: claude-haiku

extern "C" bool __cdecl sub_00401260();

struct Unk_0052B760 {
    char pad_00[0x8];  /* off 0x0 */
    void *unk08;       /* off 0x8 */
    void *unk0c;       /* off 0xc */
    signed char unk10; /* off 0x10 */
    char pad_11[0x7];  /* off 0x11 */
    signed char unk18; /* off 0x18 */
};

struct Unk_0052B760_2 {
    int(__fastcall **vtable)(void *); /* off 0x0 */
};

struct Unk_0052B760_3 {
    int(__fastcall **vtable)(void *); /* off 0x0 */
};

class Class_0052B760 {
  public:
    int sub_0052B760();
};

int Class_0052B760::sub_0052B760() {
    Unk_0052B760 *self = (Unk_0052B760 *)this;
    int edi = 0;
    if (!sub_00401260()) {
        void *o8 = self->unk08;
        int c1 = ((Unk_0052B760_2 *)o8)->vtable[1](o8);
        signed char b = self->unk10;
        signed char b1 = (signed char)((b % 3) + (signed char)(c1 * 3));
        self->unk10 = b1;
        void *oc = self->unk0c;
        int c2 = ((Unk_0052B760_3 *)oc)->vtable[1](oc);
        int bb = self->unk10;
        int q = bb / 3;
        signed char b2 = (signed char)((signed char)(q * 3) + (signed char)c2);
        self->unk10 = b2;
        int q2 = b2 / 3;
        int r2 = b2 % 3;
        if (q2 == 1 || r2 == 1)
            edi = 1;
        else if (q2 == 2 || r2 == 2)
            edi = 2;
        return edi;
    }
    if (self->unk18 == 1) {
        void *o8 = self->unk08;
        return ((Unk_0052B760_2 *)o8)->vtable[1](o8);
    }
    void *oc = self->unk0c;
    return ((Unk_0052B760_3 *)oc)->vtable[1](oc);
}

// ============================================================================
// [VERIFIED] AIActionOrConditional::vfunc_03 (0x0052BB80, 84 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Picks one of two target objects based on a stored level and notifies it, caching the choice.
// ============================================================================
// bin: pc
// va: 0x0052BB80
// what: Picks one of two target objects based on a stored level and notifies it, caching the choice.
// tool: claude-haiku
struct Tgt_0052BB80 {
    void sub_00529520();
};

class Dummy_0052BB80 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual unsigned char v4() { return 0; }
};

class Class_0052BB80 {
public:
    void sub_0052BB80();
    char pad0[8];
    Tgt_0052BB80* m8;
    Tgt_0052BB80* mc;
    signed char m10;
    Dummy_0052BB80* m14;
    unsigned char m18;
};

void Class_0052BB80::sub_0052BB80() {
    if (m18 == 0) {
        int q = m10 / 3;
        int r = m10 % 3;
        if (q == 1) {
            if (r == q) {
                m18 = m14->v4() ? 1 : 2;
            } else {
                m18 = 1;
            }
        } else {
            m18 = 2;
        }
    }
    if (m18 == 1) {
        m8->sub_00529520();
    } else {
        mc->sub_00529520();
    }
}

// ============================================================================
// [VERIFIED] AIActionOrConditional::vfunc_00 (0x0052BE50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionOrConditional::vfunc_00 (0x0052BE50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052BE70(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionOrConditional
{
public:
    virtual AIActionOrConditional* vfunc_00(int a1);
};

AIActionOrConditional* AIActionOrConditional::vfunc_00(int a1)
{
    sub_0052BE70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

