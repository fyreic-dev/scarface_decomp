// bin: pc
// va: 0x00615AE0
// verify: --match '?vfunc_10@CharacterTemplate@@'
// PARKED at 199/209 bytes (/G7; 60 of 67 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. CharacterTemplate::vfunc_10 (a ScopedHeap and a
// registration call).
// Left: the order around the call at +0x8C: the game loads the short at +0x20 into AX and calls, then loads +0x88 and
// +0x80 and pushes them with the string; ours pushes the short through ECX and interleaves the loads.
// Exact difference (jumps whose targets only shift left out):
//   +0x87 game: mov ax,word ptr [esi+0x20]
//         ours: mov cx,word ptr [esi+0x20]; push ecx; call 0xffe68c70; mov edx,[esi+0x88]
//   +0x8C game: call 0xffe68c70; mov ecx,[esi+0x88]; mov edx,[esi+0x80]
//         ours: mov eax,[esi+0x80]; push edx; push 0x732f28
//   +0x9E game: push ecx; push 0x732f28; push edx
//         ours: (nothing)
// Tried, do not repeat: the permuter's best (300 tries, this file); doctor --apply (budget 12); autosteer (self =
// this).
// what:
// tool: Claude Opus 5.5 (research swarm, T1), through the permuter

// CharacterTemplate::vfunc_10 (PC 0x00615AE0, 209 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int);
    ~Class_0043C710_and_0043C730();
    char m_pad00[0x4];
};

extern "C" char DAT_0072F5D4[];
extern "C" char DAT_00732F28[];
void __cdecl sub_00409380(int);
void __cdecl sub_00425070(int, int, int, int);
int __cdecl sub_0047E700(unsigned short);
int __cdecl sub_0047E750(unsigned short);
int __cdecl sub_006DC230(int, int);

class CharacterTemplate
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
    virtual void vfunc_09();
    virtual void vfunc_10();
    int sub_00673C00();
    char m_pad04[0x1C];
    unsigned short m_Field20; // +0x20
    char m_pad22[0x5E];
    int m_Field80; // +0x80
    char m_pad84[0x4];
    int m_Field88; // +0x88
};

void CharacterTemplate::vfunc_10()
{
    int local_14, r_ebx, t2, t3, t4;
    unsigned short t1;

    Class_0043C710_and_0043C730 local_10(10);
    r_ebx = 0;
    t1 = m_Field20;
    t2 = sub_00673C00();
    t3 = sub_0047E700(t1);
    if (t3) {
        t4 = sub_006DC230(t2, 0);
        int conv1 = (int)DAT_0072F5D4;
        local_14 = conv1;
        r_ebx = ((Object*)t3)->vfunc_04((int)(&conv1), t4);
    }
    sub_00409380(r_ebx);
    if (m_Field80) {
        if (!m_Field88) goto L_AD;
        sub_00425070(m_Field80, (int)DAT_00732F28, m_Field88, sub_0047E750(m_Field20));
    }
L_AD:
    ;
}
