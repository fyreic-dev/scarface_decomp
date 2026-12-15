// bin: pc
// va: 0x0048FF30
// PARKED at 188/189 bytes (/G7; 76 of 77 instructions in place), research swarm study "order and registers (T6)", 15
// December 2026, re-checked for this archive the same day. Class_0048FF30: works out a node's size and stores it at
// +0x2C.
// Left: one operand order: `lea eax,[ebx+eax+1]` in the game, `[eax+ebx+1]` here, for `head = attrs +
// m_Field10->vfunc_03(3) + 1`.
// Exact difference (jumps whose targets only shift left out):
//   +0x53 game: lea eax,[ebx+eax+1]
//         ours: lea eax,[eax+ebx+1]
// Tried, do not repeat: 11 spellings of that line, 3 loop forms, 8 sum forms, self = this, 46 combinations of neutral
// prefix locals, the parameter as accumulator: no change (60+ variants).
// what: Works out the node's size (header, attributes, two child lists, its own sub-nodes counted recursively) and stores it at +0x2C.
// tool: Claude Opus 5.5 (swarm2 T6)


struct Item
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int);
    Item* m_Next;
};

struct Registry { void sub_0048F890(int, int, int); };
extern "C" Registry DAT_00815068;
extern "C" int __cdecl sub_00498A00(int);

class Class_0048FF30
{
public:
    int sub_0048FF30(int a1);
    Class_0048FF30* m_Prev;
    Class_0048FF30* m_Next;
    char m_pad08[0x8];
    Item* m_Field10; // +0x10
    int m_Field14; // +0x14
    Item* m_Field18; // +0x18
    Item* m_Field1C; // +0x1C
    Item* m_Field20; // +0x20
    Class_0048FF30* m_Field24; // +0x24
    char m_pad28[0x4];
    int m_Field2C; // +0x2C
};
int Class_0048FF30::sub_0048FF30(int a1)
{
    int attrs = 0;
    if (m_Field14)
        DAT_00815068.sub_0048F890(sub_00498A00(m_Field14), 1, 0);
    for (Item* p = m_Field1C; p; p = p->m_Next)
        attrs = attrs + p->vfunc_03(3) + 1;
    int head = attrs + m_Field10->vfunc_03(3) + 1;
    int tail = m_Field18->vfunc_03(3);
    int items = 0;
    for (Item* q = m_Field20; q; q = q->m_Next)
        items += q->vfunc_03(0);
    int kids = 0;
    for (Class_0048FF30* c = m_Field24; c; c = c->m_Next)
        kids += c->sub_0048FF30(0);
    return m_Field2C = head + kids + items + tail + 11;
}
