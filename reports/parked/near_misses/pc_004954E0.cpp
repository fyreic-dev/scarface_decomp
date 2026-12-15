// bin: pc
// va: 0x004954E0
// PARKED at 112/123 bytes (/G7; 41 of 45 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_004954E0 (calls slot 5 of an item).
// Left: the test of +0x04 before +0x08 in the game (`cmp [edi+4],0` scheduled after the `lea eax,[edi+4]`), the other
// way here; and the vtable load `mov eax,[ecx]` (EDX here).
// Exact difference (jumps whose targets only shift left out):
//   +0x19 game: (nothing)
//         ours: cmp dword ptr [edi+8],0; lea eax,[edi+4]
//   +0x1B game: cmp dword ptr [edi+4],0; lea eax,[edi+4]
//         ours: (nothing)
//   +0x5F game: mov eax,[ecx]
//         ours: mov edx,[ecx]
//   (1 more place(s) like these)
// Tried, do not repeat: the permuter's best (400 tries, 41 -> 112; this file); self = this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// sub_004954E0 (PC 0x004954E0, 123 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int);
    void sub_004944F0();
    void sub_00495160();
};

extern "C" unsigned short DAT_00816F28;
extern "C" int DAT_00816F30;

class Class_004954E0
{
public:
    __forceinline int PermHelper1(int r_eax)
    {
        return r_eax;
    }
    void sub_004954E0(int a1);
    int m_Field00; // +0x00
    int m_Field04; // +0x04
};

void Class_004954E0::sub_004954E0(int a1)
{
    int r_eax, r_ebx, r_ecx, r_edi, t1;

    r_ecx = (int)this;
    r_eax = (int)(&m_Field04);
    r_edi = (int)this;
    if (!m_Field04) goto L_24;
    r_ecx = m_Field00;
L_13:
    r_eax = *(int*)r_eax;
    if (*(int*)r_eax == r_ecx) {
        r_eax = r_edi + 4;
        r_edi = PermHelper1(r_eax);
        if (*(int*)(r_edi + 4)) goto L_13;
    }
L_24:
    r_eax = *(int*)(r_edi + 4);
    r_ebx = a1;
    if (!r_eax) goto L_66;
    if (r_eax == a1) goto L_66;
    DAT_00816F28 += 1;
    t1 = *(int*)(r_edi + 4);
    *(unsigned short*)(*(int*)(r_edi + 4) + 36) += 65535;
    if (!*(unsigned short*)(t1 + 36)) {
        if (*(int*)(t1 + 24)) goto L_65;
        r_ecx = t1;
        ((Object*)r_ecx)->sub_004944F0();
        r_ecx = DAT_00816F30;
        ((Object*)r_ecx)->vfunc_05(t1);
    }
L_65:
L_66:
    r_ecx = (int)this;
    *(int*)(r_edi + 4) = r_ebx;
    ((Object*)r_ecx)->sub_00495160();
    *(unsigned short*)(r_ebx + 36) += 1;
}
