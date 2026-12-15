// bin: pc
// va: 0x004159D0
// verify: --match '?vfunc_08@AnimationAction@@'
// PARKED at 175/478 bytes (/G7; 141 of 155 instructions in place; 471 bytes built), research swarm study "census,
// first half (T0)", 15 December 2026, re-checked for this archive the same day. AnimationAction::vfunc_08 (--match
// 'vfunc_08@AnimationAction').
// Left: the game keeps three sub-object addresses of +0x18 in registers (`lea edi,[eax+0x64]; lea ebp,[eax+0xb8]`, so
// it pushes EBP) and tests `cmp [esi+0x20],0` in memory; ours forms each `lea` at its call (471 bytes for 478).
// Exact difference (jumps whose targets only shift left out):
//   +0x49 game: mov edx,[ecx]; call dword ptr [edx+0x20]
//         ours: mov eax,[ecx]; call dword ptr [eax+0x20]
//   +0x94 game: cmp dword ptr [esi+0x20],0
//         ours: mov ecx,[esi+0x20]; test ecx,ecx
//   +0x9A game: mov ecx,[esi+0x20]
//         ours: (nothing)
//   (10 more place(s) like these; 11 jump(s) whose targets only shift)
// Tried, do not repeat: the permuter's best (302 tries, 146 -> 175; this file); self = this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// AnimationAction::vfunc_08 (PC 0x004159D0, 478 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_00404770(int);
};

struct Field18
{
    void sub_0040AA60();
    void sub_0040AA80();
    void sub_0040AAE0(int);
    void sub_0040B030(int);
};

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
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual int vfunc_12();
};

struct Field24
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
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual int vfunc_12();
};

struct Object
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
    virtual void vfunc_09();
    virtual void vfunc_10(int);
    void sub_0040E8D0(int, int);
    void sub_00570890(int);
    void sub_00572FC0(int);
    void sub_00573270(int);
    void sub_00573280(int);
    void sub_00575470(int, int, int, int, int);
    void sub_00575CF0(int, int);
    void sub_00660640();
    void sub_006E51C0(int);
};

extern "C" int DAT_00825A78;
extern "C" int __cdecl sub_00443A00(int);

class AnimationAction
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
    void sub_004158B0();
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    Field10* m_Field10; // +0x10
    char m_pad14[0x4];
    Field18* m_Field18; // +0x18
    int m_Field1C; // +0x1C
    Field20* m_Field20; // +0x20
    Field24* m_Field24; // +0x24
    char m_pad28[0x2];
    unsigned char m_Field2A; // +0x2A
    unsigned char m_Field2B; // +0x2B
    char m_pad2C[0xA0];
    int m_FieldCC; // +0xCC
    int m_FieldD0; // +0xD0
    int m_FieldD4; // +0xD4
};

void AnimationAction::vfunc_08()
{
    int local_C[3], r_eax, r_ebx, r_edi;

    r_eax = m_Field0C;
    r_eax = sub_00443A00(r_eax);
    r_ebx = r_eax;
    if (!r_ebx) goto L_1D8;
    if (!m_Field18) goto L_1D8;
    if (!m_Field1C) goto L_1D8;
    r_edi = m_FieldD0;
    if (r_edi != m_FieldD4) {
        do {
            r_eax = *(int*)r_edi;
            if (r_eax) {
                ((Object*)*(int*)(r_eax + 12))->vfunc_08();
                r_eax = *(int*)r_edi;
                ((Object*)*(int*)(r_eax + 12))->vfunc_01();
                ((Object*)*(int*)r_edi)->vfunc_01();
            }
            r_edi += 4;
        } while (r_edi != m_FieldD4);
    }
    m_FieldD4 = m_FieldD0;
    int& ref2 = m_FieldCC;
    r_eax = ref2;
    if (!r_eax) {
        r_eax = m_Field24->vfunc_12();
        ((Object*)r_eax)->vfunc_10(0x3F800000);
        if (!m_Field20) goto L_D1;
        r_eax = m_Field20->vfunc_12();
        ((Object*)r_eax)->vfunc_10(0x3F800000);
        goto L_D1;
    }
    if (r_eax == 1) {
        r_eax = m_Field20->vfunc_12();
        ((Object*)r_eax)->vfunc_10(0x3F800000);
        m_Field18->sub_0040AA80();
    }
L_D1:
    m_Field18->sub_0040AA60();
    ((Object*)r_ebx)->sub_006E51C0(-0x40800000);
    ((Object*)r_ebx)->sub_00572FC0(-0x40800000);
    r_eax = (int)m_Field18;
    r_edi = r_eax + 100;
    ((Object*)(r_eax + 16))->sub_0040E8D0(5, 1);
    ((Object*)r_edi)->sub_0040E8D0(5, 1);
    ((Object*)(r_eax + 184))->sub_0040E8D0(5, 1);
    Field18*& ref1 = m_Field18;
    ref1->sub_0040B030(1);
    ((Object*)r_ebx)->sub_00575470(0, 0, 0, 0, 0);
    ((Object*)r_ebx)->sub_00575CF0(0, 2);
    m_Field18->sub_0040AAE0(0);
    if (m_Field2A) {
        r_eax = (int)m_Field18;
        *(unsigned char*)(r_eax + 557) &= 127;
    }
    if (m_Field2B) {
        sub_004158B0();
    }
    r_edi = r_ebx + 432;
    if (r_edi) {
        r_eax = (int)m_Field10;
        r_eax += 84;
        local_C[0] = *(int*)r_eax;
        local_C[1] = *(int*)(r_eax + 4);
        r_eax = *(int*)(r_eax + 8);
        local_C[2] = r_eax;
        ((Object*)((int)(&local_C[0])))->sub_00660640();
        ((Object*)r_edi)->sub_00570890((int)(&local_C[0]));
    }
    r_eax = DAT_00825A78;
    if (r_eax) {
        if (r_ebx == r_eax) goto L_1BF;
    }
    m_Field10->sub_00404770(0);
*(bool*)(r_ebx + 357) = false;
    L_1BF:
    ((Object*)r_ebx)->sub_00573270(0);
    ((Object*)r_ebx)->sub_00573280(0);
L_1D8:
    ;
}
