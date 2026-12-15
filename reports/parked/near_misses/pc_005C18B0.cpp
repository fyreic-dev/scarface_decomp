// bin: pc
// va: 0x005C18B0
// PARKED at 420/444 bytes (/G7; 143 of 147 instructions in place), research swarm study "switches and loops (T8)", 15
// December 2026, re-checked for this archive the same day. Class_005C18B0: steps the slot machine by its state.
// Left: each case's temporary: the game computes its address (`lea ecx,[esp+N]`) before `push eax` (the outer call's
// last argument) and the string push, ours right before the call.
// Exact difference (jumps whose targets only shift left out):
//   +0x2C game: lea ecx,[esp+8]
//         ours: (nothing)
//   +0x36 game: (nothing)
//         ours: lea ecx,[esp+0x10]
//   +0xB1 game: lea ecx,[esp+0xc]
//         ours: (nothing)
//   (5 more place(s) like these)
// Tried, do not repeat: the result of 0x0049B020 in a local first, an inline member or free inline wrapper (not
// expanded: 31), a named local with a member "constructor" (436 B), /G6 (worse); self = this (this pass): no change.
// what: Steps the slot machine by its state: starts all three reels (sound, the stop prompt), or stops the next reel on a valid symbol, plays its sound and moves to the next state; after the third reel it settles the result.
// tool: claude-opus-5-5 (swarm2 T8)

class Class_004182B0
{
public:
    Class_004182B0(const char* text);
    unsigned int m_Field00;
};

struct Outer_0049AF50;
extern "C" bool __cdecl sub_0049AF50(Outer_0049AF50* a, const Class_004182B0& name, int c);
extern "C" int __cdecl sub_0049B020(Outer_0049AF50* a);
extern "C" int __cdecl sub_00431630(int a1);
extern "C" int __cdecl sub_00431600();

class Class_00438190
{
public:
    void sub_00438190(int a1);
};

struct Prompt_005C18B0
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19();
    virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23();
    virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31();
    virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35();
    virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38();
    virtual void vfunc_39(const char* text, int a2, int a3);
};

struct Listener_005C18B0
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02();
    virtual void vfunc_03(int value);
};

class Class_005C18B0
{
public:
    void sub_005C18B0();
    void sub_005C14F0(int* symbol);
    void sub_005C17F0();
    char m_pad00[0x28];
    Outer_0049AF50* m_Sound;       // +0x28
    bool m_SoundOn;                // +0x2C
    char m_pad2D[0x7];
    Class_00438190* m_Reels[3];    // +0x34
    Prompt_005C18B0* m_Prompt;     // +0x40
    char m_pad44[0x8];
    Listener_005C18B0* m_Listener; // +0x4C
    int m_Field50;                 // +0x50
    int m_Field54;                 // +0x54
    char m_pad58[0x10];
    int m_State;                   // +0x68
    char m_pad6C[0xC];
    int m_Symbols[3];              // +0x78
    bool m_Spinning[3];            // +0x84
};

void Class_005C18B0::sub_005C18B0()
{
    switch (m_State) {
    case 0:
        if (m_SoundOn) {
            int v = sub_0049B020(m_Sound);
            sub_0049AF50(m_Sound, Class_004182B0("slot_open"), v);
        }
        sub_00431630(-m_Field54);
        m_Field50 = sub_00431600();
        if (m_Listener)
            m_Listener->vfunc_03(m_Field50);
        m_Spinning[0] = m_Spinning[1] = m_Spinning[2] = true;
        m_State = 1;
        m_Prompt->vfunc_39("[SLOTMACHINE_STOP]", 0, 0);
        break;
    case 1:
        if (m_SoundOn) {
            int v = sub_0049B020(m_Sound);
            sub_0049AF50(m_Sound, Class_004182B0("slot_bar"), v);
        }
        m_Spinning[0] = false;
        sub_005C14F0(&m_Symbols[0]);
        m_Reels[0]->sub_00438190(m_Symbols[0]);
        m_State = 2;
        break;
    case 2:
        if (m_SoundOn) {
            int v = sub_0049B020(m_Sound);
            sub_0049AF50(m_Sound, Class_004182B0("slot_bar"), v);
        }
        m_Spinning[1] = false;
        sub_005C14F0(&m_Symbols[1]);
        m_Reels[1]->sub_00438190(m_Symbols[1]);
        m_State = 3;
        break;
    case 3:
        if (m_SoundOn) {
            int v = sub_0049B020(m_Sound);
            sub_0049AF50(m_Sound, Class_004182B0("slot_bar"), v);
        }
        m_Spinning[2] = false;
        sub_005C14F0(&m_Symbols[2]);
        m_Reels[2]->sub_00438190(m_Symbols[2]);
        sub_005C17F0();
        break;
    }
}
