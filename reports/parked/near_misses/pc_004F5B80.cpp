// bin: pc
// va: 0x004F5B80
// verify: --match '?vfunc_01@StartupManager@@'
// PARKED at 103/107 bytes (/G7; 35 of 36 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. StartupManager::vfunc_01 (--match
// 'vfunc_01@StartupManager').
// Left: one instruction's place: the game zeroes the loop index before `mov edi,eax` (the call result), ours after.
// Exact difference (jumps whose targets only shift left out):
//   +0x3A game: (nothing)
//         ours: mov edi,eax
//   +0x3C game: mov edi,eax
//         ours: (nothing)
// Tried, do not repeat: the index must be `unsigned` (`int` 70, a pointer walk 71); the handle declared before or
// after the index, `const`, in the `for` header: all 103; permuter 300 tries; autosteer.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// StartupManager::vfunc_01 (PC 0x004F5B80, 107 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00736268[];
extern "C" char DAT_0073E468[];
extern "C" char DAT_007C85A0[];
extern "C" void __cdecl sub_00464E00(int, int);
extern "C" int __cdecl sub_0047E690(int);
extern "C" void __cdecl sub_0047F310(int);
extern "C" void __cdecl sub_0047FFE0(int, int, int, int, int);

class StartupManager
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2);
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

int StartupManager::vfunc_01(int a1, int a2)
{
    if (!m_Field24) {
        sub_0047F310(0x42040000);
        sub_00464E00(0, 0);
        sub_00464E00(1, 1);
        sub_00464E00(2, 1);
        for (unsigned int i = 0, handle = sub_0047E690((int)DAT_0073E468); i < 4; i++)
            sub_0047FFE0(((int*)DAT_007C85A0)[i], 0, (int)DAT_00736268, 0, handle);
    }
    return 1;
}
