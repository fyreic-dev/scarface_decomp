// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISResourceLoaderAction.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISResourceLoaderAction::vfunc_12 (0x0058FDA0, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the linked record is missing or flagged, and the two local flags are not both set.
// ============================================================================
// bin: pc
// va: 0x0058FDA0
// what: Returns true when the linked record is missing or flagged, and the two local flags are not both set.
// tool: claude-haiku
// sub_0058FDA0 (0x00180A50, 35 bytes)
struct Unk_0058FDA0 {
    char pad_00[0x16];   /* off 0x0 */
    unsigned char unk16; /* off 0x16 */
};

class Class_0058FDA0 {
  public:
    bool sub_0058FDA0(int arg0);
    char m_pad00[0xC];       /* off 0x00 */
    Unk_0058FDA0 *m_Field0C; /* off 0x0C */
    bool m_Field10;          /* off 0x10 */
    bool m_Field11;          /* off 0x11 */
};

bool Class_0058FDA0::sub_0058FDA0(int arg0) {
    Unk_0058FDA0 *ptr = m_Field0C;

    if ((!ptr || (ptr->unk16 & 0x7F)) && (!m_Field10 || !m_Field11)) {
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] NISResourceLoaderAction::vfunc_04 (0x0058FDD0, 47 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns success when both inputs are absent or runs the regular check.
// ============================================================================
// bin: pc
// va: 0x0058FDD0
// what: Returns success when both inputs are absent or runs the regular check.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0058FDD0.cpp --va 0x0058FDD0 --bin pc --match sub_0058FDD0@O
struct Node {char pad[22];unsigned char flags;__forceinline int empty(){if(flags&127)return 0;return 1;}};
struct O {char pad[12];Node* ptr;bool a,b;unsigned char sub_0058FDD0();__forceinline unsigned char check(){if(ptr)return ptr->empty();return a&&b;}};
unsigned char O::sub_0058FDD0() {
 if(!ptr && !a) return 1;
 return check();
}

// ============================================================================
// [VERIFIED] NISResourceLoaderAction::vfunc_07 (0x00591750, 393 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00591750
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_00591750 (PC 0x00591750, 393 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0043EE40(int);
    void sub_005F7980(int);
    int sub_006027F0(int, int);
    void sub_00604320();
};

extern "C" int DAT_0072F244;
extern "C" char DAT_00736508[];
extern "C" char DAT_007365A0[];
extern "C" char DAT_0074A380[];
extern "C" char DAT_0074A39C[];
extern "C" char DAT_0074A3B0[];
extern "C" char DAT_0074A3C8[];
extern "C" int DAT_0080ECF4;
extern "C" unsigned char DAT_00822C14;
extern "C" int DAT_0082C020;
extern "C" char sub_0058FD80[];
extern "C" char sub_00591710[];
extern "C" void __cdecl sub_00438CE0(int);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CCA0(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" void __cdecl sub_0047F3C0(int, int, int);
extern "C" int __cdecl sub_0047FCE0(int, int, int);
extern "C" void __cdecl sub_0047FD90(int, int);
extern "C" void __cdecl sub_004801D0(int);
extern "C" int __cdecl sub_005A4810(void);
extern "C" int __cdecl sub_006DC230(int, int);

class Class_00591750
{
public:
    bool sub_00591750(int a1);
};

bool Class_00591750::sub_00591750(int a1)
{
    int r_ebp, r_edi, r_esi, t4, t9, t18, t25;

    r_esi = (int)this;
    r_edi = sub_0043CE20(32, 9);
    if (r_edi) {
        ((Object*)r_edi + 4)->sub_00604320();
    } else {
        r_edi = 0;
    }
    t4 = sub_006DC230(*(int*)(r_esi + 8) + 20, 0);
    r_ebp = DAT_0072F244;
    *(int*)r_edi = t4;
    *(int*)(r_edi + 4) = *(int*)(r_esi + 8) + 20;
    *(int*)(r_edi + 16) = *(int*)(r_esi + 8) + 84;
    *(int*)(r_edi + 20) = 0;
    *(int*)(r_edi + 24) = 0;
    if (DAT_00822C14) {
        if (((int (__cdecl*)(int, int))r_ebp)(*(int*)(r_esi + 8) + 20, (int)DAT_0074A3C8)) goto L_D9;
        *(bool*)(r_esi + 16) = true;
        *(bool*)(r_esi + 17) = false;
        r_edi = sub_0043CC30((int)DAT_00736508);
        sub_00438CE0((int)DAT_00736508);
        t9 = sub_005A4810();
        r_edi = (unsigned short)((unsigned short)sub_0047FCE0((int)DAT_007365A0, sub_0043CCA0(r_edi), t9));
        sub_0047F3C0(r_edi, (int)sub_00591710, r_esi);
        sub_0047FD90(r_edi, (int)DAT_0074A3B0);
        sub_004801D0(r_edi);
        return true;
    }
L_D9:
    if (!((int (__cdecl*)(int, int))r_ebp)(*(int*)(r_esi + 8) + 20, (int)DAT_0074A39C)) {
        *(bool*)(r_esi + 18) = true;
        *(bool*)(r_esi + 19) = false;
        r_esi = sub_0043CC30((int)DAT_00736508);
        sub_00438CE0((int)DAT_00736508);
        t18 = sub_005A4810();
        r_esi = (unsigned short)((unsigned short)sub_0047FCE0((int)DAT_007365A0, sub_0043CCA0(r_esi), t18));
        sub_0047F3C0(r_esi, (int)sub_0058FD80, 0);
        sub_0047FD90(r_esi, (int)DAT_0074A380);
        sub_004801D0(r_esi);
        return true;
    }
    ((Object*)DAT_0080ECF4)->sub_0043EE40(r_edi);
    t25 = ((Object*)DAT_0082C020)->sub_006027F0(*(int*)(r_edi + 16), 2);
    *(int*)(r_esi + 12) = t25;
    ((Object*)t25)->sub_005F7980(128);
    return true;
}

// ============================================================================
// [VERIFIED] NISResourceLoaderAction::vfunc_03 (0x00591DD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISResourceLoaderAction::vfunc_03 (0x00591DD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005916A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISResourceLoaderAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISResourceLoaderAction* vfunc_03(int a1);
};

NISResourceLoaderAction* NISResourceLoaderAction::vfunc_03(int a1)
{
    sub_005916A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

