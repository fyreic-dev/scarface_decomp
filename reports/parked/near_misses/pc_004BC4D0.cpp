// bin: pc
// va: 0x004BC4D0
// PARKED at 132/266 bytes (/G7; 79 of 83 instructions in place; 267 bytes built), research swarm study "register
// arguments (T2)", 15 December 2026, re-checked for this archive the same day. Fills a free table entry (the count at
// 0x7C6C90, the id counter at 0x81D84C); caller of the register-argument callee 0x004BC1B0.
// Left: the count load `mov ebp,[0x7c6c90]` scheduled between `push ebp` and `push esi` in the game (later here), and
// the id counter: the game's `mov dx,[g]; mov [ecx+0Ch],dx; add dx,1; mov [g],dx` where ours does `add word ptr
// [g],1`.
// Exact difference (jumps whose targets only shift left out):
//   +0x2 game: mov ebp,[0x7c6c90]
//        ours: (nothing)
//   +0xA game: (nothing)
//        ours: mov ebp,[0]
//   +0x81 game: mov ebp,[0x7c6c90]
//         ours: (nothing)
//   (2 more place(s) like these; 5 jump(s) whose targets only shift)
// Tried, do not repeat: the entry filled by an inline Init with seven arguments, the count file-local `static`, a
// stand-in static callee in EDI (R13); `n = g; g = n + 1` spills n.
// Next: the counter as a member of a struct global at 0x0081D840 (0x0081D84C is its +0x0C).
// what:
// tool: Claude Opus 5.5 (research swarm, T2)

extern "C" unsigned short DAT_0081D84C;
struct Class_004BC4A0
{
    int m_Field00;
    int m_Field04;
    char m_Field08;
    char m_Field09;
    char m_pad0A[2];
    unsigned short m_Field0C;
    char m_pad0E[2];
    int m_Field10;
    int m_Field14;
    int m_Field18;
    int m_Field1C;
    int m_Field20;
    int m_Field24;
    inline void Init(char kind, int a, int b, int c, int d, int f, int g) {
        m_Field00 = a; m_Field04 = b; m_Field08 = kind; m_Field0C = DAT_0081D84C++;
        m_Field10 = c; m_Field14 = d; m_Field18 = f; m_Field09 = 0; m_Field1C = 0; m_Field20 = 0; m_Field24 = g;
    }
};

static unsigned int DAT_007C6C90;
extern "C" Class_004BC4A0* DAT_0081D840;
extern "C" unsigned short DAT_0081D84C;

void StandIn_Use(int);
int StandIn_Get(Class_004BC4A0*);

// stand-in body: not the real 0x004BC1B0, it only gives the call its register argument (edi) as the game has it
static __declspec(noinline) void sub_004BC1B0(Class_004BC4A0* o, int a, int b)
{
    int x = StandIn_Get(o);
    StandIn_Use(x);
    StandIn_Use(x);
    StandIn_Use(x);
    StandIn_Use(x);
    StandIn_Use(o->m_Field1C);
    StandIn_Use(o->m_Field1C);
    StandIn_Use(a);
    StandIn_Use(b);
}

// 0x004BC4A0, inlined here
static void sub_004BC4A0(Class_004BC4A0* o)
{
    if (o->m_Field08) {
        if (o->m_Field09) {
            o->m_Field08 = 4;
            sub_004BC1B0(o, 0, 0);
            if (o->m_Field09)
                return;
        }
        o->m_Field08 = 0;
    }
}

int __cdecl sub_004BC4D0(char kind, int a, int b, int c, int d, int f, int g)
{
    for (;;) {
        int best = -1;
        unsigned int oldest = 0;
        for (unsigned int i = 0; i < DAT_007C6C90; i++) {
            Class_004BC4A0* e = &DAT_0081D840[i];
            if (e->m_Field08 == 0) {
                DAT_0081D840[i].Init(kind, a, b, c, d, f, g);
                return i;
            }
            if (e->m_Field08 == 2) {
                unsigned int age = DAT_0081D84C - e->m_Field0C;
                if (age > oldest) {
                    best = i;
                    oldest = age;
                }
            }
        }
        if (best == -1)
            return -1;
        sub_004BC4A0(&DAT_0081D840[best]);
    }
}
