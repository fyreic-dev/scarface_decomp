// bin: pc
// va: 0x004704C0
// verify: --match '??0MaskRenderable@renderer@@'
// PARKED at 137/138 bytes (/G7; 47 of 48 instructions in place), research swarm study "destructors and constructors
// (T4)", 15 December 2026, re-checked for this archive the same day. Renderer::MaskRenderable's constructor.
// Left: one SIB byte: `mov ecx,[esi+eax]` (offset + array) in the game, `[eax+esi]` here.
// Exact difference (jumps whose targets only shift left out):
//   +0x55 game: mov ecx,[esi+eax]
//         ours: mov ecx,[eax+esi]
// Tried, do not repeat: (T4) 7 spellings: index, `+ i`, `i[a]`, an inline Entry(i), byte offsets both ways, a local
// array pointer; an unsigned or counting-down loop changes the loop (85); (this pass) self = this, a non-const local
// for 0x24, a local for the shader, a local for the kind: no change; the entry array in a local: 44.
// Next: the other steppers of COMPILER_NOTES (research swarm, `[offset + pointer]`): a local for a tested field, a
// `bool` for a test; the sibling 0x0046D780 matched with self = this.
// what: MaskRenderable's constructor: builds the Renderable base (1), sets kind 0x1000 and, given a drawable, sets flag 0x24 on each of its shaders and attaches it (0x00473E70).
// tool: Claude Opus 5.5

class Shader
{
public:
    void sub_00703300(int flag);
};

struct ShaderEntry                      // 16 bytes
{
    Shader* m_Shader;
    char m_pad04[0xC];
};

class Drawable
{
public:
    int Count() const { return m_Last - m_First; }
    char m_pad00[0x44];
    ShaderEntry* m_First;               // +0x44
    ShaderEntry* m_Last;                // +0x48
};

namespace renderer {

// Renderable, named for its constructor and destructor.
class Class_00474BA0_and_00474930
{
public:
    Class_00474BA0_and_00474930(int a1);
    virtual ~Class_00474BA0_and_00474930();
    void sub_00473E70(Drawable* drawable, int a2, int a3);
    char m_pad04[0x50];
    int m_Field54;                      // +0x54
    char m_pad58[0x2C];
};

class MaskRenderable : public Class_00474BA0_and_00474930
{
public:
    MaskRenderable(Drawable* a1, int a2);
};

MaskRenderable::MaskRenderable(Drawable* a1, int a2) : Class_00474BA0_and_00474930(1)
{
    m_Field54 = 0x1000;
    if (a1) {
        int count = a1->Count();
        for (int i = 0; i < count; i++)
            a1->m_First[i].m_Shader->sub_00703300(0x24);
        sub_00473E70(a1, 0, 0);
    }
}

}
