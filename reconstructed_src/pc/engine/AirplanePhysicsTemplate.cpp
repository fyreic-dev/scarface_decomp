// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AirplanePhysicsTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AirplanePhysicsTemplate::vfunc_00 (0x0061B6E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AirplanePhysicsTemplate::vfunc_00 (0x0061B6E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D3F4[];

class AirplanePhysicsTemplate
{
public:
    virtual void* vfunc_00();
};

void* AirplanePhysicsTemplate::vfunc_00()
{
    return DAT_0082D3F4;
}

// ============================================================================
// [VERIFIED] AirplanePhysicsTemplate::vfunc_01 (0x0061B6F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AirplanePhysicsTemplate::vfunc_01 (0x0061B6F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0061B680(void);
extern "C" void __cdecl sub_0043CE70(int);

class AirplanePhysicsTemplate
{
public:
    virtual void vfunc_00();
    virtual AirplanePhysicsTemplate* vfunc_01(int a1);
};

AirplanePhysicsTemplate* AirplanePhysicsTemplate::vfunc_01(int a1)
{
    sub_0061B680();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AirplanePhysicsTemplate::vfunc_04 (0x0061B710, 276 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets several sub-objects, then parses two string fields and stores a derived offset from each into integer fields.
// ============================================================================
// bin: pc
// va: 0x0061B710
// what: Resets several sub-objects, then parses two string fields and stores a derived offset from each into integer fields.
// how: read
// tool: claude-haiku
struct Foo {
    void sub_0062AD70(int);
    void sub_004CD2C0();
    void sub_004C15C0();
    void sub_004C1660();
    void sub_004C1720();
    void sub_004C1900();
    void sub_004BF5B0(int);
    void sub_0061B710(int);
};

struct Unk_0061B710 {
    char pad_00[0xD0];  /* off 0x0 */
    Foo field_D0;       /* off 0xD0 */
    char pad_D1[0x3F];  /* off 0xD1 */
    int field_110;      /* off 0x110 */
    char pad_114[0x74]; /* off 0x114 */
    Foo field_188;      /* off 0x188 */
    char pad_189[0xF];  /* off 0x189 */
    int field_198;      /* off 0x198 */
    Foo field_19C;      /* off 0x19C */
    char pad_19D[0x37]; /* off 0x19D */
    Foo field_1D4;      /* off 0x1D4 */
    char pad_1D5[0x23]; /* off 0x1D5 */
    Foo field_1F8;      /* off 0x1F8 */
    char pad_1F9[0x1F]; /* off 0x1F9 */
    char *field_218;    /* off 0x218 */
    int field_21C;      /* off 0x21C */
    char *field_220;    /* off 0x220 */
    int field_224;      /* off 0x224 */
};

extern "C" char *__cdecl sub_00444540(char *, int);
extern "C" int __cdecl sub_007027CC(char *, int, char *, char *, int);
extern "C" int __cdecl sub_00443A00(int);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E00BC[];

void Foo::sub_0061B710(int a) {
    Unk_0061B710 *self = (Unk_0061B710 *)this;
    int r;
    int v;

    this->sub_0062AD70(a);
    self->field_D0.sub_004CD2C0();
    self->field_188.sub_004C15C0();
    self->field_19C.sub_004C1660();
    self->field_1D4.sub_004C1720();
    self->field_1F8.sub_004C1900();

    r = 0;
    {
        char *s = self->field_218;
        if (s && *s) {
            s = sub_00444540(s, 0);
            v = sub_007027CC(s, 0, DAT_007B8C70, DAT_007E00BC, 0);
            ((Foo *)&self->field_21C)->sub_004BF5B0(v);
            if (sub_00443A00(self->field_21C)) {
                r = sub_00443A00(self->field_21C) + 0x20;
            }
        }
    }
    self->field_110 = r;

    r = 0;
    {
        char *s = self->field_220;
        if (s && *s) {
            s = sub_00444540(s, 0);
            v = sub_007027CC(s, 0, DAT_007B8C70, DAT_007E00BC, 0);
            ((Foo *)&self->field_224)->sub_004BF5B0(v);
            if (sub_00443A00(self->field_224)) {
                r = sub_00443A00(self->field_224) + 0x20;
            }
        }
    }
    self->field_198 = r;
}

