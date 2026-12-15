// bin: pc
// va: 0x004A7120
// PARKED at 85/167 bytes (/G7; 74 of 79 instructions in place; 165 bytes built), research swarm study "census, first
// half (T0)", 15 December 2026, re-checked for this archive the same day. Class_004A7120 (unsigned compares, a
// pointer step).
// Left: block layout: the game puts the `mov ebx,[ebx]; jmp` step at the end (+0x58) and enters it by `jb`, ours
// inline after `jae`; and one compare's operands swapped (`cmp ecx,edx` in the game).
// Exact difference (jumps whose targets only shift left out):
//   +0x38 game: jb 0x58
//         ours: jae 0x3e; mov ebx,[ebx]; jmp 0x4b
//   +0x58 game: mov ebx,[ebx]; jmp 0x47
//         ours: (nothing)
//   +0x7E game: cmp ecx,edx
//         ours: cmp edx,ecx
//   (1 more place(s) like these; 11 jump(s) whose targets only shift)
// Tried, do not repeat: the permuter's best (400 tries, 55 -> 85; this file); self = this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// sub_004A7120 (PC 0x004A7120, 167 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_006F24C0(int);
};

class Class_004A7120
{
public:
    __forceinline int PermHelper1(int r_eax)
    {
        return r_eax;
    }
    int sub_004A7120(int a1);
};

int Class_004A7120::sub_004A7120(int a1)
{
    int local_4, r_eax, r_ebp, r_ebx, r_ecx, r_edi, r_edx, r_esi;

    r_edi = r_ecx = (int)this;
    r_ebx = *(int*)r_edi;
    r_eax = r_edi + 4;
    local_4 = (int)this;
    if (r_ebx == r_eax) goto L_4E;
    r_ebp = a1;
    r_esi = *(int*)r_ebp;
    r_edx = *(int*)(r_ebp + 4);
L_20:
    if (r_ebx) {
        r_eax = r_ebx + -12;
    } else {
        r_eax = 0;
    }
    r_ecx = *(int*)r_eax;
    r_eax = *(int*)(r_eax + 4);
    if (!((unsigned int)r_eax <= (unsigned int)r_edx)) goto L_58;
    if ((unsigned int)r_edx <= (unsigned int)r_eax) {
        if ((unsigned int)r_esi < (unsigned int)r_ecx) goto L_58;
    }
    if ((unsigned int)r_edx < (unsigned int)r_eax) goto L_5C;
    if ((unsigned int)r_edx <= (unsigned int)r_eax) {
        if ((unsigned int)r_esi <= (unsigned int)r_ecx) goto L_5C;
    }
    r_ebx = *(int*)(r_ebx + 4);
L_47:
    r_eax = r_edi + 4;
    if (r_ebx != r_eax) goto L_20;
L_4E:
    r_eax = 0;
    { int r = r_eax; return r; }
L_58:
    r_ebx = *(int*)r_ebx;
    goto L_47;
L_5C:
    r_ecx = r_edi;
    r_eax = ((Object*)r_ecx)->sub_006F24C0(r_ebx);
    if (!r_eax) goto L_98;
L_68:
    r_ecx = *(int*)(r_ebp + 4);
    r_edx = *(int*)(r_eax + -8);
    r_esi = *(int*)r_ebp;
    r_edi = *(int*)(r_eax + -12);
    if ((unsigned int)r_ecx >= (unsigned int)r_edx) {
        if ((unsigned int)r_ecx <= (unsigned int)r_edx) {
            if ((unsigned int)r_esi < (unsigned int)r_edi) goto L_98;
        }
        if ((unsigned int)r_ecx > (unsigned int)r_edx) goto L_98;
        if (!((unsigned int)r_edx > (unsigned int)r_ecx)) {
            if ((unsigned int)r_esi > (unsigned int)r_edi) goto L_98;
        }
        r_ecx = local_4;
        r_ebx = PermHelper1(r_eax);
        r_eax = ((Object*)r_ecx)->sub_006F24C0(r_eax);
        if (r_eax) goto L_68;
    }
L_98:
    if (!r_ebx) goto L_4E;
    r_eax = r_ebx + -12;
    return r_eax;
}
