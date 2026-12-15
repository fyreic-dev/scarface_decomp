// bin: pc
// va: 0x0043EFE0
// PARKED at 380/394 bytes (/G7; 120 of 122 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_0043EFE0: finds an entry (Find, rule R4) and
// swap-removes it (sibling of the matched 0x0043EE70).
// Left: two loads scheduled one instruction earlier here: `mov ecx,[ebp+0x158]` (first/last loaded last-first in the
// game) and `mov eax,[esp+0x38]` (a1 loaded above the `je` in the game).
// Exact difference (jumps whose targets only shift left out):
//   +0x6 game: (nothing)
//        ours: mov ecx,[ebp+0x158]
//   +0xC game: mov ecx,[ebp+0x158]
//        ours: (nothing)
//   +0x3B game: (nothing)
//         ours: mov eax,[esp+0x38]
//   (1 more place(s) like these)
// Tried, do not repeat: the first element in a local, a member list with Begin/End: same; permuter 400 tries; self =
// this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

// sub_0043EFE0 (PC 0x0043EFE0, 394 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int);
    void sub_00401DE0(int);
    void sub_00402280(int);
    void sub_004032C0(int);
    void sub_0040D670(int);
    void sub_004350F0(int);
    void sub_004352B0(int, int);
    void sub_00435420();
    void sub_00437770(int, int);
    void sub_005722A0(int);
    int sub_00668780(int);
};

extern "C" int DAT_007FD2D0;
extern "C" int DAT_007FD2D8;
extern "C" void __cdecl sub_00463340(int, int);
extern "C" void __cdecl sub_004635D0(int, int);

template <class T> inline T* Find(T* first, T* last, const T& v)
{
    for (; first != last; ++first)
        if (*first == v)
            return first;
    return last;
}

struct IntList
{
    int* m_First;
    int* m_Last;
    int* m_End;
    int* Begin() const { return m_First; }
    int* End() const { return m_Last; }
};

class Class_0043EFE0
{
public:
    int sub_0043EFE0(int a1);
    char m_pad00[0x154];
    IntList m_List; // +0x154
};

int Class_0043EFE0::sub_0043EFE0(int a1)
{
    char local_28[40];
    int local_2C, local_30, r_eax, r_ebp, r_ecx, r_edi, r_esi;

    r_ebp = (int)this;
    local_30 = (int)this;
    local_2C = (int)Find(m_List.Begin(), m_List.End(), a1);
    if (local_2C == (int)m_List.End()) goto L_17A;
    r_eax = a1;
    r_esi = *(int*)(r_eax + 428);
    if (!r_esi) goto L_155;
    r_edi = *(int*)(r_esi + 376);
    r_eax = *(int*)(r_edi + 12);
    if (r_eax) {
        r_ebp = *(int*)(r_eax + 16);
        if (r_ebp) {
            *(bool*)(r_ebp + 36) = true;
            r_ecx = *(int*)(r_edi + 316);
            r_eax = ((Object*)r_ecx)->sub_00668780(DAT_007FD2D8);
            r_ecx = r_ebp;
            ((Object*)r_ebp)->vfunc_07(r_eax);
        }
        r_ebp = local_30;
    }
    r_eax = *(int*)(r_edi + 12);
    if (r_eax) {
        r_ebp = *(int*)(r_eax + 12);
        if (r_ebp) {
            *(bool*)(r_ebp + 36) = true;
            r_eax = DAT_007FD2D0;
            r_ecx = *(int*)(r_edi + 316);
            r_eax = ((Object*)r_ecx)->sub_00668780(r_eax);
            r_ecx = r_ebp;
            ((Object*)r_ebp)->vfunc_07(r_eax);
        }
        r_ebp = local_30;
    }
    r_ecx = r_esi;
    ((Object*)r_ecx)->sub_00402280(1);
    r_edi = *(int*)(r_edi + 12);
    if (r_edi) {
        r_edi = *(int*)(r_edi + 20);
        if (!r_edi) goto L_D7;
        *(bool*)(r_edi + 36) = true;
    }
L_D7:
    r_ecx = r_esi;
    ((Object*)r_ecx)->sub_004032C0(0);
    r_ecx = r_esi;
    ((Object*)r_ecx)->sub_00401DE0(1);
    r_eax = *(int*)(r_esi + 172);
    sub_00463340(r_eax, 0);
    r_ecx = *(int*)(r_esi + 176);
    sub_004635D0(r_ecx, 0);
    r_edi = *(int*)(r_esi + 380);
    if (r_edi) {
        r_ecx = (int)(&local_28);
        ((Object*)r_ecx)->sub_00437770(0, 0x3F800000);
        r_ecx = r_edi;
        ((Object*)r_ecx)->sub_004352B0(1, 0);
        r_ecx = r_edi;
        ((Object*)r_ecx)->sub_00435420();
        r_ecx = r_edi;
        ((Object*)r_ecx)->sub_004350F0((int)(&local_28));
        r_ecx = *(int*)(r_esi + 376);
        if (!r_ecx) goto L_154;
        r_eax = (int)(&local_28);
        ((Object*)r_ecx)->sub_0040D670(r_eax);
    }
L_154:
L_155:
    r_ecx = a1;
    ((Object*)r_ecx)->sub_005722A0(0);
    *(int*)(r_ebp + 344) += -4;
    r_eax = *(int*)(r_ebp + 344);
    r_ecx = local_2C;
    if ((unsigned int)r_ecx < (unsigned int)r_eax) {
        *(int*)r_ecx = *(int*)r_eax;
    }
L_17A:
    return r_eax;
}
