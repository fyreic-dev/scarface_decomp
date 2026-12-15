// bin: pc
// va: 0x00528870
// PARKED at 139/145 bytes (/G7; 52 of 58 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. Class_00528870 (reads the global at 0x7CB5F4, file-local
// here).
// Left: register choice: the game loads the global into EDX and a1 into ECX (`mov edx,[0x7cb5f4]; mov
// ecx,[esp+0x10]`), ours ECX and EAX; and later `mov eax,[esi]; push eax` in the game, `mov esi,[esi]; push esi`
// here.
// Exact difference (jumps whose targets only shift left out):
//   +0x36 game: mov edx,[0x7cb5f4]; mov ecx,[esp+0x10]; push edx
//         ours: mov ecx,[0x7cb5f4]; mov eax,[esp+0x10]; push ecx
//   +0x43 game: mov [ebx+esi*8+4],ecx
//         ours: mov [ebx+esi*8+4],eax
//   +0x80 game: mov eax,[esi]; push eax
//         ours: mov esi,[esi]; push esi
// Tried, do not repeat: doctor --apply (budget 12): no move helped; permuter 300 tries; autosteer (self = this): no
// change.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_00528870 (PC 0x00528870, 145 bytes)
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
    virtual void vfunc_07();
    void sub_004BF5B0(int);
    int sub_00528420(int, int);
};

static int DAT_007CB5F4;    // file-local: the game's instruction order needs it
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" int __cdecl sub_00443A00(int);

class Class_00528870
{
public:
    int sub_00528870(int a1);
};

int Class_00528870::sub_00528870(int a1)
{
    int r_eax, r_ebx, r_edi, r_esi;

    r_ebx = (int)this;
    r_esi = 0;
    r_edi = r_ebx + 8;
    do {
        r_eax = *(int*)r_edi;
        r_eax = sub_00443A00(r_eax);
        if (!r_eax) goto L_32;
        r_esi += 1;
        r_edi += 8;
    } while (r_esi < 4);
L_2A:
    r_eax = 0;
    return r_eax;
L_32:
    if (r_esi < 0) goto L_2A;
    *(int*)(r_ebx + (r_esi * 8) + 4) = a1;
    int mem1 = sub_0043CE20(116, DAT_007CB5F4);
    r_eax = mem1 ? (((Object*)mem1)->sub_00528420(0, 10)) : 0;
    r_esi = r_ebx + (r_esi * 8) + 8;
    ((Object*)r_esi)->sub_004BF5B0(r_eax);
    r_eax = *(int*)r_esi;
    r_eax = sub_00443A00(r_eax);
    ((Object*)r_eax)->vfunc_07();
    r_eax = *(int*)r_esi;
    r_eax = sub_00443A00(r_eax);
    return r_eax;
}
