// bin: pc
// va: 0x00445090
// PARKED at 183/267 bytes (/G7; 94 of 102 instructions in place; 272 bytes built), research swarm study "census,
// first half (T0)", 15 December 2026, re-checked for this archive the same day. Class_00445090 (calls 0x444A70,
// stores a -1 key into a new entry).
// Left: the -1 key stores: the game makes ECX = -1 and stores through a copy (`or ecx,-1; mov edx,eax; mov [edx],ecx;
// mov [edx+4],ecx; mov [edx+8],cx`), ours stores immediates (5 bytes longer); then one argument push sits after `add
// esp,8` here.
// Exact difference (jumps whose targets only shift left out):
//   +0xB3 game: or ecx,0xffffffff; mov edx,eax; mov [edx],ecx; mov [edx+4],ecx; ...
//         ours: mov dword ptr [eax],0xffffffff; mov dword ptr [eax+4],0xffffffff; mov word ptr [eax+8],0xffff
//   +0xD5 game: mov ecx,[esp+0x18]; push ecx
//         ours: (nothing)
//   +0xE2 game: (nothing)
//         ours: mov ecx,[esp+0x20]; add esp,8; push ecx
//   (1 more place(s) like these; 10 jump(s) whose targets only shift)
// Tried, do not repeat: the nested call's argument fixed (rule R9); the key written in the constructor body, the init
// list, a Clear(), through `&m_Key`, placement new of the key, an assigned temporary; permuter 400 tries; autosteer
// (2 variants).
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

// sub_00445090 (PC 0x00445090, 267 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: ecx is not known here (left as 0).

struct Field18
{
    int sub_00444A70(int, int, int);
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual int vfunc_16();
    int sub_00495630();
};

extern "C" int DAT_0072F1F0;
extern "C" int DAT_0080EE9C;
extern "C" int __cdecl sub_00498B10(int, int);
extern "C" int __cdecl sub_004C0CE0(int);

class Class_00445090
{
public:
    virtual int vfunc_00(int);
    int sub_00445090(int a1, int a2, int a3);
    char m_pad04[0x14];
    Field18* m_Field18; // +0x18
};

int Class_00445090::sub_00445090(int a1, int a2, int a3)
{
    int r_eax, r_edi;

    r_eax = *(int*)this;
    ((void (__cdecl*)(void))*(int*)r_eax)();
    r_eax = ((Object*)vfunc_00(a1))->sub_00495630();
    r_edi = r_eax;
    if (r_edi) {
        r_eax = *(unsigned char*)(r_edi + 14);
        if (r_eax == -1) goto L_105;
        r_eax = a2;
        if (a2) {
            r_eax = ((int (__cdecl*)(int))DAT_0072F1F0)(a2);
            if (r_eax < 0) goto L_105;
            if (r_eax >= 1) goto L_105;
        }
        if (*(unsigned char*)(r_edi + 15)) {
            *(int*)(*(unsigned short*)(r_edi + 12) + (int)this) = a3;
            r_edi = *(int*)(r_edi + 8);
            if (!r_edi) goto L_105;
            r_eax = ((int (__cdecl*)(int))r_edi)((int)this);
            return r_eax;
        }
        if (!*(int*)(r_edi + 4)) goto L_105;
        r_eax = a3;
        r_eax = ((int (__cdecl*)(int, int))*(int*)(r_edi + 4))((int)this, sub_004C0CE0(a3));
        return r_eax;
    }
    if (!m_Field18) {
        r_eax = ((Object*)DAT_0080EE9C)->vfunc_16();
        if (r_eax) {
            *(int*)(r_eax + 12) = (int)this;
            *(int*)r_eax = 0 | -1;
            *(int*)(r_eax + 4) = 0 | -1;
            *(unsigned short*)(r_eax + 8) = (unsigned short)(0 | -1);
        } else {
            r_eax = 0;
        }
        m_Field18 = (Field18*)r_eax;
    }
    r_eax = a2;
    if (a2) {
        if (!*(unsigned char*)r_eax) goto L_F5;
        r_eax = sub_00498B10(a2, 0);
        r_eax = m_Field18->sub_00444A70(a1, r_eax, a3);
        return r_eax;
    }
L_F5:
    r_eax = m_Field18->sub_00444A70(a1, 0, a3);
L_105:
    return r_eax;
}
