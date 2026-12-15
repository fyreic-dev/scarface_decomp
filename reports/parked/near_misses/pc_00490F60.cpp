// bin: pc
// va: 0x00490F60
// PARKED at 87/99 bytes (/G7; 30 of 38 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Makes a named entry (0x496880), copies the name in and
// returns it.
// Left: the inline copy loop: the game copies dst to EDX, enters the loop by `jmp` and moves the char through AL;
// ours keeps dst in EAX, the char in CL and falls into the loop.
// Exact difference (jumps whose targets only shift left out):
//   +0x47 game: mov ecx,edi; mov edx,eax; jmp 0x50; lea ecx,[ecx]; ...
//         ours: mov edx,edi; lea esp,[esp]; mov cl,byte ptr [edx]; mov byte ptr [eax],cl
//   +0x5A game: test al,al
//         ours: add eax,1; test cl,cl
// Tried, do not repeat: the `strlen` intrinsic and a hand do/while copy (87); `strcpy` intrinsic 69, `while ((*d++ =
// *s++))` 72, `d = e->m_Name` 69, an inline CopyString 69; permuter 400 tries.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

#include <string.h>
#pragma intrinsic(strlen)

struct Pool_00490F60
{
    void* sub_00496880(int);
};

struct Entry_00490F60
{
    char m_pad00[0x10];
    char* m_Name;   // +0x10
    char m_pad14[0x8];
    bool m_Flag;    // +0x1C
};

extern "C" Pool_00490F60* DAT_00815184;
extern "C" void __cdecl sub_00490A00(Entry_00490F60*);

Entry_00490F60* __cdecl sub_00490F60(const char* name, bool flag)
{
    Entry_00490F60* e = (Entry_00490F60*)DAT_00815184->sub_00496880(32);
    sub_00490A00(e);
    char* copy = (char*)DAT_00815184->sub_00496880(strlen(name) + 1);
    e->m_Flag = flag;
    e->m_Name = copy;
    const char* src = name;
    char c;
    do {
        c = *src;
        *copy = c;
        ++src;
        ++copy;
    } while (c);
    return e;
}
