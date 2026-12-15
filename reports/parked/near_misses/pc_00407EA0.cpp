// bin: pc
// va: 0x00407EA0
// PARKED at 434/506 bytes (/G7; 87 of 154 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_00407EA0: releases and clears a run of members
// (+0xAC..+0x194).
// Left: the zero register: EBX in the game, EDI here, so every compare and store differs by one register and the
// block at +0xBD is laid out differently.
// Exact difference (jumps whose targets only shift left out):
//   +0x9 game: (nothing)
//        ours: push edi
//   +0xB game: xor ebx,ebx; cmp [esi+0x18c],ebx; push edi
//        ours: xor edi,edi; cmp [esi+0x18c],edi
//   +0x1C game: cmp ecx,ebx
//         ours: cmp ecx,edi
//   (33 more place(s) like these; 3 jump(s) whose targets only shift)
// Tried, do not repeat: `bool` arguments for the release calls, inline release helpers; autosteer (self = this and a
// store through a pointer per member store, 12 variants): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

// sub_00407EA0 (PC 0x00407EA0, 506 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field178
{
    void sub_0040AAE0(int);
};

struct Field17C
{
    void sub_004352B0(int, int);
    int sub_00435360();
};

struct Field50
{
    void sub_00572200();
    int sub_00572890();
    int sub_00572C30();
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    void sub_00408C90();
    void sub_0040C710();
    void sub_00434E70();
};

extern "C" int DAT_007FCFC4;
extern "C" void __cdecl sub_00420750(int);
extern "C" int __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_00462340(int);
extern "C" int __cdecl sub_0049AEC0(int);

class Class_00407EA0
{
public:
    int sub_00407EA0();
    char m_pad00[0x50];
    Field50* m_Field50; // +0x50
    char m_pad54[0x58];
    int m_FieldAC; // +0xAC
    int m_FieldB0; // +0xB0
    int m_FieldB4; // +0xB4
    int m_FieldB8; // +0xB8
    int m_FieldBC; // +0xBC
    int m_FieldC0; // +0xC0
    char m_padC4[0xB0];
    int m_Field174; // +0x174
    Field178* m_Field178; // +0x178
    Field17C* m_Field17C; // +0x17C
    int m_Field180; // +0x180
    char m_pad184[0x8];
    int m_Field18C; // +0x18C
    int m_Field190; // +0x190
    int m_Field194; // +0x194
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

int Class_00407EA0::sub_00407EA0()
{
    int r_eax, r_edi, t1;

    DAT_007FCFC4 += 1;
    if (m_Field18C) {
        Release_01(*(Object**)&(m_Field18C));
        m_Field18C = 0;
    }
    r_eax = m_FieldB8;
    if (r_eax) {
        sub_00420750(r_eax);
        m_FieldB8 = 0;
    }
    r_eax = m_FieldBC;
    if (r_eax) {
        sub_00420750(r_eax);
        m_FieldBC = 0;
    }
    r_eax = m_FieldC0;
    if (r_eax) {
        sub_00420750(r_eax);
        m_FieldC0 = 0;
    }
    r_eax = m_Field50->sub_00572890();
    if ((unsigned char)r_eax) {
        m_Field50->sub_00572200();
        goto L_D9;
    }
    if (m_Field17C) {
        r_eax = m_Field17C->sub_00435360();
        if (!r_eax) goto L_AB;
        if (*(int*)(r_eax + 52) == 2) goto L_D9;
    }
L_AB:
    r_eax = m_Field50->sub_00572C30();
    if (!((unsigned char)r_eax)) {
        if (m_Field178) {
            m_Field178->sub_0040AAE0(0);
        }
        if (!m_Field17C) goto L_D9;
        m_Field17C->sub_004352B0(1, 0);
    }
L_D9:
    r_edi = (int)(&m_FieldAC);
    if (m_FieldAC) {
        sub_00462340((int)(&m_FieldAC));
        *(int*)r_edi = 0;
    }
    r_edi = (int)(&m_FieldB0);
    if (m_FieldB0) {
        sub_00462340((int)(&m_FieldB0));
        *(int*)r_edi = 0;
    }
    r_edi = (int)(&m_FieldB4);
    if (m_FieldB4) {
        sub_00462340((int)(&m_FieldB4));
        *(int*)r_edi = 0;
    }
    r_eax = m_Field174;
    if (r_eax) {
        r_eax = sub_0049AEC0(r_eax);
        m_Field174 = 0;
    }
    r_edi = (int)m_Field17C;
    if (r_edi) {
        ((Object*)r_edi)->sub_00434E70();
        r_eax = sub_0043CE70(r_edi);
        m_Field17C = 0;
    }
    r_edi = (int)m_Field178;
    if (r_edi) {
        ((Object*)r_edi)->sub_0040C710();
        r_eax = sub_0043CE70(r_edi);
        m_Field178 = 0;
    }
    r_edi = m_Field180;
    if (r_edi) {
        ((Object*)r_edi)->sub_00408C90();
        r_eax = sub_0043CE70(r_edi);
        m_Field180 = 0;
    }
    r_edi = m_Field190;
    if (r_edi) {
        r_eax = *(int*)r_edi;
        *(int*)(r_edi + 4) = r_eax;
        if (r_eax) {
            sub_0043CE70(r_eax);
        }
        r_eax = sub_0043CE70(r_edi);
        m_Field190 = 0;
    }
    r_edi = m_Field194;
    if (r_edi) {
        r_eax = *(int*)r_edi;
        *(int*)(r_edi + 4) = r_eax;
        if (r_eax) {
            sub_0043CE70(r_eax);
        }
        r_eax = sub_0043CE70(r_edi);
        m_Field194 = 0;
    }
    m_Field50 = 0;
    return r_eax;
}
