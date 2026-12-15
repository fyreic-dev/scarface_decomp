// bin: pc
// va: 0x0040AF00
// PARKED at 72/98 bytes (/G7; 30 of 33 instructions in place), research swarm study "floats (T7)", 15 December 2026,
// re-checked for this archive the same day. Class_0040AF00: starts a blend on the owner's controller.
// Left: the game stores the bool `b->m24 = true` (and loads a2) before `fld b->m20; fst b->m18`, and the `m10 = 0`
// store after them; cl hoists the float load above the byte store.
// Exact difference (jumps whose targets only shift left out):
//   +0xD game: (nothing)
//        ours: fld dword ptr [eax+0x20]
//   +0x11 game: (nothing)
//         ours: fst dword ptr [eax+0x18]
//   +0x15 game: fld dword ptr [eax+0x20]; fst dword ptr [eax+0x18]
//         ours: (nothing)
//   (2 more place(s) like these)
// Tried, do not repeat: 15 spellings: an inline Begin(), SetOn(), locals, chained `=`, `extern`/`static` 1.0; the
// value goes through the FPU only when `m20` is held in a float local; 1.0 as `extern "C" float DAT_00763FFC` (72,
// against 68); self = this (this pass): no change.
// what: Starts a blend on the owner's controller (flag on, from its current weight towards one over 300) and hands it a position and a value.
// tool: claude-opus-5-5 (swarm2 T7), by hand

extern "C" float DAT_00763FFC;
struct Vector_0040AF00 { float x, y, z; };

class Blend_0040AF00
{
public:
    void sub_0066C030(Vector_0040AF00 a1, int a2, void* a3);
    char m_pad00[0x10];
    float m_Field10; // +0x10
    float m_Field14; // +0x14
    float m_Field18; // +0x18
    float m_Field1C; // +0x1C
    float m_Field20; // +0x20
    bool m_Field24;  // +0x24
};

struct Owner_0040AF00 { char m_pad00[0x14]; Blend_0040AF00* m_Field14; };
struct Thing_0040AF00 { char m_pad00[0x60]; char m_Field60[4]; };

class Class_0040AF00
{
public:
    void sub_0040AF00(const Vector_0040AF00& a1, int a2);
    char m_pad00[0x8];
    Thing_0040AF00* m_Field08; // +0x08
    Owner_0040AF00* m_Field0C; // +0x0C
};

void Class_0040AF00::sub_0040AF00(const Vector_0040AF00& a1, int a2)
{
    Blend_0040AF00* b = 0;
    if (m_Field0C) b = m_Field0C->m_Field14;
    b->m_Field24 = true;
    float w = b->m_Field20;
    b->m_Field18 = w;
    b->m_Field14 = 300.0f;
    b->m_Field10 = 0.0f;
    b->m_Field1C = DAT_00763FFC - w;
    b->sub_0066C030(a1, a2, m_Field08->m_Field60);
}
